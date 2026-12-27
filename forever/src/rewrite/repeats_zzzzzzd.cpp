// Many kinds once more: birds that land, bars of colours, how large lines are together, things shown with a light of their own, animals ridden that go on, guests that look at animals, buy, sit down and ride, plants watered,
// repairs looked at, pages counted, what scenery costs, icons put on a page, what stands between two squares, steps drawn for riders (tested by tools/equiv/tests/repeats_zzzzzzd.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "language_text.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzzd;

template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
struct Place { float x, y, z; };
struct Bits { uint32_t x, y, z; };   // (a place as it is, not reckoned with)
struct Rect { float left, top, right, bottom; };
struct Matrix { uint32_t all[16]; };
enum : uint32_t { NO_NUMBER = 0x7f7fffff, ONE = 0x3f800000, NONE_YET = 0xbf800000, WRITER = 0x12f84c8, LAND = 0x1311650, PEOPLE = 0x1306cd0, MAP = 0x130625c, MARKET = 0x1306194, TIMES_TABLE = 0x1341930, SELLS_KIND = 0x130694c };
constexpr Matrix UNMOVED = {{ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE}};
struct Turn { uint32_t rows[3][4]; int32_t times; };
constexpr Turn UNTURNED = {{{ONE, 0, 0, NO_NUMBER}, {0, ONE, 0, NO_NUMBER}, {0, 0, ONE, NO_NUMBER}}, 0};

void *writer_there() {   // (it keeps itself)
    if (!at(WRITER))
        if (void *const room = memory(0x38)) of(0x699ea0, room);
    return at<void *>(WRITER);
}
uint8_t *land_there() {   // ninety squares each way, when it was not made before
    enum : uint32_t { SQUARES = 90 };
    if (!at(LAND)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), (uint32_t)SQUARES, (uint32_t)SQUARES);
    }
    uint8_t *const land = at<uint8_t *>(LAND);
    made_known(land);
    return land;
}
uint8_t *grid_there() { return in<uint8_t *>(land_there(), 0x54); }
uint8_t *grid_known() {
    void *const land = called<void *>(0x40a090);
    made_known(land);
    return in<uint8_t *>(land, 0x54);
}
uint8_t *market() {
    uint8_t *const its = at<uint8_t *>(MARKET);
    return its ? its : called<uint8_t *>(0x708520);
}
uint32_t day_length() {
    enum : uint32_t { LONG = 0x5c };
    void *const its = at<void *>(TIMES_TABLE);
    return in(its ? its : called<void *>(0x9ead70), LONG);
}
Exact luck() { return called<Exact>(0x475180); }
void keeps_as(void *slot, uint32_t assign, uint32_t table, void *object) {   // refers to it from here on
    struct { uint32_t words[5]; void *object; uint8_t is_kept; } reference;
    in_place::reference_to(reference.words, object);
    reference.words[0] = table, reference.object = object, reference.is_kept = 1;
    tell(assign, slot, &reference);
    of(0x40f730, &reference);
}
struct Referring {   // to an object, for a while
    uint32_t words[7];
    Referring(uint32_t maker, void *object) { tell(maker, words, object); }
    Referring(const Referring &) = delete;
    ~Referring() { of(0x40f730, words); }
};
void refers_to(void *reference, void *object) {
    forget((uint8_t *)reference);
    refer((uint8_t *)reference, of<uint8_t *>(0x805700, object));
}

// somebody: what they say, what they do now and how far they are with it
enum Somebody : uint32_t { SAYS = 0xe0, STATE = 0x190, STEP = 0x194, WAITED = 0x1a4, MOTION = 0xb8, MOTION_TIME = 0xbc, SPEED = 0x118, STANDS = 0x318, GOES_TO = 0x1c0, OBJECT = 0xc, SELLS = 0x31c, POSE = 0x50, MOVES = 0xdc, STANDS_STILL = 0x13c, LASTS = 0xfc35d8, MOOD = 0x40c, OTHER_MOOD = 0x41c, IS_CALM = 0x10edbd8, GUEST_OF = 0x44c };
enum : uint32_t { NOTHING = 0, TURNED_AWAY = 1, TURNED_TO = 2 };
void says(uint8_t *self, uint32_t what, void *first = nullptr, void *second = nullptr) {   // (about two objects, or nothing)
    enum : uint32_t { REFERENCE = 0x14 };
    struct Said { uint32_t what; void *first, *second; } said = {what, first, second};
    call_in_place(in(*(void **)self, SAYS), self, 4 + 2 * REFERENCE, [](uint8_t *area, void *context) {
        const Said &its = *(const Said *)context;
        const auto made = [](uint8_t *where, void *object) {
            if (object) tell(0x40f6e0, where, object);
            else of(0x42e030, where);
        };
        made(area + 4 + REFERENCE, its.second);
        made(area + 4, its.first);
        *(uint32_t *)area = its.what;
    }, &said);
}
void now_does(uint8_t *self, uint32_t state, uint32_t step) { tell(0x7cd220, self, state, step); }
void *goes_to(uint8_t *self) { return in<void *>(in<void *>(self, GOES_TO), OBJECT); }
uint8_t *goes_to(uint8_t *self, uint32_t kind) {
    void *const object = goes_to(self);
    return object ? part_in(object, kind) : nullptr;
}
void moves_as(uint8_t *self, uint32_t motion) {
    in(self, MOTION) = motion;
    in(self, MOTION_TIME) = 0;
}
void stands_still(uint8_t *self) {
    ask(self, STANDS_STILL);
    moves_as(self, in(self, STANDS));
}
bool motion_is_over(uint8_t *self) { return in<float>(self, MOTION_TIME) > at<const float>(LASTS + in(self, MOTION) * 4); }
void *home_of(uint8_t *self) { return of<void *>(0x758b10, self); }
void looks(uint8_t *self) { of(0x7c3100, self); }
void mood_moved(uint8_t *self, Exact by) {   // one or both of them, between none and all
    const auto moved = [&](uint32_t which) {
        float &mood = in<float>(self, which);
        mood = kept(by + mood);
        if (mood > 1.0f) mood = 1;
        if (mood < 0) mood = 0;
    };
    moved(MOOD);
    if (!at(IS_CALM)) moved(OTHER_MOOD);
}
void paid(int32_t money, uint32_t what) { tell(0x6bce00, the_park(), money, what, 0u, 0u); }

// ---- 0xa19310 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gull_takes(uint8_t *self, float time) {   // down to the thing, stood by it, up again
    g_repeats_zzzzzzd++;
    enum : uint32_t { WINGS = 0xc4, WINGS_TIME = 0xc8, WINGS_CHANGED = 0xcc, WINGS_BEAT = 0xd4, GULL_STATE = 0x68, GULL_STEP = 0x6c, STATE_TIME = 0x70, THING = 0x124, THING_KIND = 0x1306bf8, THING_PLACE = 0x50, WAY = 0x100, WAY_KIND = 0x13426cc, WAY_BEGINS = 0x1c, WAY_GOES_ON = 0x20, GULL_POSE = 0x80, AHEAD = 0xa0 };
    enum State : uint32_t { RESTS = 0x200, GOES_FOR_THING = 0x201 };
    enum Step : uint32_t { BEGINS, COMES_DOWN, EATS, LEAVES };
    enum Wings : uint32_t { SPREAD = 2, FOLDED = 8 };
    constexpr int32_t BEATS = 3;
    const auto is_at = [self](Step step) { return in(self, GULL_STATE) == GOES_FOR_THING && in(self, GULL_STEP) == step; };
    const auto rests = [self] {
        in(self, GULL_STATE) = RESTS;
        in(self, GULL_STEP) = in(self, STATE_TIME) = 0;
    };
    const auto wings = [self](Wings how) {
        if (in(self, WINGS) == how) return;
        in(self, WINGS) = how;
        in(self, WINGS_TIME) = in(self, WINGS_BEAT) = 0;
        self[WINGS_CHANGED] = 1;
    };
    const auto thing = [self] { return part_of(&in(self, THING), THING_KIND); };
    const auto way = [self] { return other<WAY_KIND>(self, WAY); };
    const auto goes_on = [&] { return ask<uint8_t>(way(), WAY_GOES_ON, self, time) != 0; };
    if (is_at(BEGINS)) {
        wings(SPREAD);
        if (uint8_t *const its = thing()) {
            void *const down = made_new(0xa0, 0xa181b0, 0u, 0u, 0u);
            tell(0xa17520, down, its + THING_PLACE, 0u, 10.0f, 20.0f, 0.3f);
            of(0xa103f0, self + WAY);
            const Referring reference(0xa10390, down);
            tell(0xa11790, self + WAY, reference.words);
            in(self, GULL_STEP) = COMES_DOWN;
        } else rests();
    }
    if (is_at(COMES_DOWN)) {
        uint8_t *const its = thing();
        if (!its || !way()) rests();
        else if (!goes_on()) {   // it is there: level, and folds its wings
            in(self, GULL_STEP) = EATS;
            const Bits ahead = in<Bits>(self, AHEAD);
            const Place up = {0, 1, 0};
            Turn turn = UNTURNED;
            tell(0xbed6e0, &turn, &up, &ahead);
            Matrix pose;
            for (uint32_t r = 0; r < 3; r++) {
                memcpy(&pose.all[r * 4], turn.rows[r], 3 * sizeof(uint32_t));
                pose.all[r * 4 + 3] = 0;
            }
            memcpy(&pose.all[12], its + THING_PLACE, sizeof(Bits));
            pose.all[15] = ONE;
            in<Matrix>(self, GULL_POSE) = pose;
            wings(FOLDED);
        }
    }
    if (is_at(EATS) && (!thing() || in<int32_t>(self, WINGS_BEAT) > BEATS)) {
        in(self, GULL_STEP) = LEAVES;
        ask(way(), WAY_BEGINS, self);
    }
    if (is_at(LEAVES) && !goes_on()) rests();
}

// ---- 0xad6ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colours_bar_shown(uint8_t *self) {   // a laser's colours from one to the next, and what they are together
    g_repeats_zzzzzzd++;
    enum : uint32_t { LASER = 0xf4, LASER_KIND = 0x13ce508, BAR = 0x110, PICTURE = 8, LEFT = 0x7c, RIGHT = 0x84, RED = 0xff0000ff };
    enum : uint32_t { STOPS = 0x40, LONG = 0x48, STOPS_MANY = 0x4c, STOP_SIZE = 0x20, STOP_COLOUR = 4, COLOUR_KIND = 0x13ce47c, PICKER = 0x13ce468, COLOUR = 0x40 };
    constexpr float EDGE_WIDE = 8, HIGH = 2, LOW = 14, PART = 1.0f / 255;
    void *const painter = called<void *>(0x402f70);
    const auto picture = [self] { return in<uint8_t *>(in<void *>(self, BAR), PICTURE); };
    float before = EDGE_WIDE, sums[3] = {0, 0, 0};
    uint32_t colour = RED;
    int32_t many = 0;
    if (other<LASER_KIND>(self, LASER)) {
        const uint32_t its_picture = in(in<void *>(picture(), 0xc), 4);
        const float wide = kept(((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT)) - 16.0f);
        uint8_t *const colours = of<uint8_t *>(0xaccd60, other<LASER_KIND>(self, LASER));
        many = in<int32_t>(colours, STOPS_MANY);
        const auto colour_of = [&](int32_t i) {
            void *const its = other<COLOUR_KIND>(in<uint8_t *>(colours, STOPS), i * STOP_SIZE + STOP_COLOUR);
            return in(its ? part_in(its, PICKER) : nullptr, COLOUR);
        };
        if (many) {
            uint32_t last = colour_of(0);
            for (int32_t i = 0; i < many; i++) {
                const float to = kept((Exact)wide / in<float>(colours, LONG) * in<float>(in<uint8_t *>(colours, STOPS), i * STOP_SIZE) + EDGE_WIDE);
                colour = colour_of(i);
                const uint32_t corners[] = {last, colour, last, colour};
                last = colour;
                const auto part = [colour](uint32_t k) { return (Exact)(int32_t)(colour >> (16 - 8 * k) & 0xff) * PART; };
                sums[0] = kept(part(0) + sums[0]), sums[1] = kept(part(1) + sums[1]), sums[2] = kept((Exact)kept(part(2)) + sums[2]);
                const Rect where = {before, HIGH, to, LOW};
                tell(0x6950b0, painter, &where, in(picture(), 4), its_picture, 0u, corners);
                before = to;
            }
        }
    }
    {
        const Rect where = {before, HIGH, kept(((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT)) - EDGE_WIDE), LOW};
        tell(0x6957f0, painter, &where, picture(), &colour, 0u);
    }
    if (many) {
        const Exact share = 1.0f / (Exact)many;
        colour = 0xffffff;
        for (const float sum : sums) colour = colour << 8 | (uint32_t)whole((Exact)sum * share * 255.0f);
    }
    tell(0x6ad0b0, self, colour);
    of(0x6ace50, self);
}

// ---- 0xae1850 ------------------------------------------------------------------------------------------------------------------------------------------------------
Rect *__fastcall lines_size(uint8_t *self) {   // of all of them, each from where the one before ends, reckoned again when they were changed
    g_repeats_zzzzzzd++;
    enum : uint32_t { LINES = 0x40, LINES_MANY = 0x44, SIZE = 0x1c, LINE_KIND = 0x13ce570, POINTS = 0x40, POINTS_MANY = 0x50, AREA = 0x50, IS_CHANGED = 0x60 };
    struct Point { float x, y; };
    Rect &area = in<Rect>(self, AREA);
    if (!self[IS_CHANGED]) return &area;
    area = {0, 0, 0, 0};
    Point sum = {0, 0};
    for (int32_t i = 0; i < in<int32_t>(self, LINES_MANY); i++) {
        const auto line = [=] { return other<LINE_KIND>(in<uint8_t *>(self, LINES), i * SIZE); };
        if (!line()) continue;
        const auto point = [&](bool is_last) {
            const Point none = {0, 0};
            void *const its = line();
            const uint32_t many = in(its, POINTS_MANY);
            return many ? in<const Point *>(its, POINTS)[is_last ? many - 1 : 0] : none;
        };
        const Point first = point(false);
        Rect its;
        tell(0xae0890, line(), &its);
        const auto least = [](float now, Exact its_own) {
            const float one = kept(its_own);
            return one > now ? now : one;
        };
        const auto most = [](float now, Exact its_own) {
            const float one = kept(its_own);
            return one >= now ? one : now;
        };
        area = {least(area.left, (Exact)its.left + sum.x), least(area.top, (Exact)its.top + sum.y), most(area.right, (Exact)its.right + sum.x), most(area.bottom, (Exact)its.bottom + sum.y)};
        const Point last = point(true);
        sum = {kept((Exact)last.x - first.x + sum.x), kept((Exact)last.y - first.y + sum.y)};
    }
    self[IS_CHANGED] = 0;
    return &area;
}

// a thing shown alone, with a light of its own that comes over the shoulder of who looks
struct Light {
    uint32_t kind, type;
    float colour[4], glint[4], shade[4];
    uint32_t unknown38[6];
    Bits way;
    uint32_t unknown5C;
    float reach;
    uint32_t unknown64[7];
    Light() { of(0x4548d0, this); }
};
static_assert(sizeof(Light) == 0x80 && offsetof(Light, way) == 0x50 && offsetof(Light, reach) == 0x60);
enum Device : uint32_t { STATES_KEPT = 0x38, LIGHT_SET = 0x88, LIGHT_ON = 0x8c };
Bits way_turned(const float *way) {   // half a radian about what is upright
    Turn turn = UNTURNED;
    tell(0xbedf70, &turn, 0.5f);
    const auto &rows = *(const float(*)[3][4])turn.rows;
    const auto by = [&](uint32_t r, uint32_t c) { return (Exact)rows[r][c] * way[r]; };
    const auto sum = [&](uint32_t c) { return kept((Exact)kept((Exact)kept(by(0, c)) + kept(by(1, c))) + kept(by(2, c))); };
    const Place turned = {kept(((Exact)kept(by(0, 0)) + by(1, 0)) + by(2, 0)), sum(1), sum(2)};
    return *(const Bits *)&turned;
}
void lit(void *device, Light &light, const Bits &way) {   // by that one only
    light.kind = light.type = 3;
    light.way = way;
    light.reach = 1000000;
    ask(device, LIGHT_SET, 0u, &light);
    for (uint32_t i = 0; i < 4; i++) ask(device, LIGHT_ON, i, (uint32_t)(i == 0));
}
void coloured(float (&to)[4], float how) { to[0] = to[1] = to[2] = how, to[3] = 1; }
void drawing_done(void *device) {
    ask(device, STATES_KEPT);
    of(0x9fcaf0, called<void *>(0x425920));
}

// ---- 0x484f60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall icon_drawn(uint8_t *self, uint8_t *what) {   // one mesh, one shape with its bones, or a picture that looks at whoever sees it
    g_repeats_zzzzzzd++;
    enum : uint32_t { VIEWED = 0x160, WAY = 0x1a0, MESH_OF = 0x18, LOOK = 4, SHAPE = 0x10, SHAPES = 0x10ffa14, PICTURES = 0x10ff9c4, DEFAULT = 0x10f2fa0 };
    enum Kind : uint32_t { KIND = 0, ITS_MESH = 8, PICTURE_WIDE = 0x20, PICTURE_HIGH = 0x24, PICTURE_FROM = 0x28, A_MESH = 0, A_SHAPE = 3, A_PICTURE = 4 };
    if (!in(what, 0)) return;
    void *const device = at<void *>(SCREEN);
    ask(device, STATES_KEPT);
    placed_as(device, 1, self + VIEWED);
    const Bits way = way_turned(&in<const float>(self, WAY));
    Light light;
    coloured(light.colour, 1);
    coloured(light.glint, 0.25f);
    coloured(light.shade, 0.4f);
    lit(device, light, way);
    uint8_t *const its = in<uint8_t *>(in<void *>(in<void *>(what, 0), MESH_OF), 0);
    const uint32_t kind = in(its, KIND);
    if (kind == A_MESH) {
        const Matrix still = UNMOVED;
        void *const mesh = tell<void *>(0xcec560, called<void *>(0xcec500), in(its, ITS_MESH), kind, (uint32_t)DEFAULT);
        tell(0xcf0740, mesh, &still, in(what, LOOK), 0u, 1.0f, 0u);
    } else if (kind == A_SHAPE) {
        tell(0x40c300, at<void *>(SHAPES), in(what, SHAPE));
        void *const shape = tell<void *>(0x40c380, at<void *>(SHAPES), in(what, SHAPE));
        ((void(__fastcall *)(void *, uint32_t, uint32_t, float, int32_t))0xccc720)(shape, in(what, LOOK), 0, 1, -1);
    } else if (kind == A_PICTURE) {
        const uint32_t *const from = &in(its, PICTURE_FROM);
        const uint32_t part[] = {from[0], from[2], from[1], from[3]};
        const Place none = {0, 0, 0}, up = {0, 1, 0};
        tell(0x409830, at<void *>(PICTURES), in(in<void *>(what, LOOK), 0), &none, in(its, PICTURE_WIDE), in(its, PICTURE_HIGH), -1, &up, part);
    }
    drawing_done(device);
}

// ---- 0xb42410 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall model_drawn(uint8_t *self) {   // where it is, what is drawn put together in room of the moment when that is enough
    g_repeats_zzzzzzd++;
    enum : uint32_t { LOOK = 0x120, MODEL = 0x124, VIEWED = 0x190, WAY = 0x1d0, IS_FLAT = 0x1106c84, MODEL_PLACED = 0x10, LISTS = 0x13d0944, PUT_TOGETHER = 0xf9981c, ENOUGH = 0x4000 };
    if (!in(self, MODEL)) return;
    void *const device = at<void *>(SCREEN);
    ask(device, STATES_KEPT);
    placed_as(device, 1, self + VIEWED);
    const Bits way = way_turned(&in<const float>(self, WAY));
    Light light;
    if (at(IS_FLAT)) {
        for (uint32_t i = 0; i < 4; i++) light.colour[i] = 0;
        coloured(light.glint, 0);
        coloured(light.shade, 0.9f);
    } else {
        coloured(light.colour, 1);
        coloured(light.glint, 0.25f);
        coloured(light.shade, 0.4f);
    }
    lit(device, light, way);
    const auto model = [self] { return in<uint8_t *>(self, MODEL); };
    in<Matrix>(model(), MODEL_PLACED) = UNMOVED;
    of(0xb83510, model());
    if (!at(LISTS)) called(0xbc0e70);
    void *const lists = at<void *>(LISTS);
    const uint32_t size = tell(0xbc0cf0, lists, 1u);
    alignas(16) uint8_t own[ENOUGH];
    uint8_t *const room = size > ENOUGH ? (uint8_t *)room_for_many(size) : own;
    struct { uint32_t table; uint8_t *from, *end; } together = {PUT_TOGETHER, room, room + size};
    tell(0xbc0d10, lists, &together);
    tell(0xb82a30, model(), device, in(self, LOOK), 1u, lists);
    of(0xbc2070, lists);
    if (size > ENOUGH) freed(room);
    drawing_done(device);
}

// ---- 0xa4b1a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall counter_laid_out(uint8_t *self) {   // as wide as it has digits, as large as all of it is shown; its letters are other ones in English
    g_repeats_zzzzzzd++;
    enum : uint32_t { SCALES = 0x1342900, DIGITS = 0xe8, LABEL = 0xec, SIGN = 0xf0, NUMBER = 0xf4, WORDS = 0xf8, FONT = 0xec, COLOURS = 0xe4, HOW_HELD = 6 };
    enum : uint32_t { ENGLISH_FONT = 0x12fe854, ENGLISH_COLOUR = 0x12f9570, FONT_NAME = 0x12fd54c, OTHER_COLOUR = 0x12f93cc, PALE = 0xfff7f2f2, WHITE = 0xffffffff };
    const auto digits = [self] { return (Exact)in<int32_t>(self, DIGITS); };
    const float right = kept(digits() * digits() * 10.0f + 268.0f);
    Rect sign = {0, 0, 97, 97}, number = {268, 3, right, 97}, label = {46, 3, 268, 97};
    float scale[2];
    tell(0xa452e0, at<void *>(SCALES), scale);
    const auto scaled = [&](Rect &its) {
        const Rect now = {kept((Exact)scale[0] * its.left), kept((Exact)scale[1] * its.top), kept((Exact)scale[0] * its.right), kept((Exact)scale[1] * its.bottom)};
        tell(0xbe7450, &its, &now);
    };
    scaled(sign), scaled(number), scaled(label);
    bool is_plain;
    {
        const Text now(language());
        is_plain = same_text(now.block, "English") || called<uint8_t>(0x4533c0);
    }
    const auto words = [self] { return in<uint8_t *>(self, WORDS); };
    tell(0xbd14e0, words() + FONT, (uint32_t)(is_plain ? ENGLISH_FONT : FONT_NAME));
    const uint32_t colour = at(is_plain ? ENGLISH_COLOUR : OTHER_COLOUR);
    in(words(), COLOURS) = colour;
    in(words(), COLOURS + 4) = colour;
    const auto placed = [self](uint32_t which, const Rect &where) {
        of(0x6b0990, in<void *>(self, which));
        tell(0x6b1640, in<void *>(self, which), (uint32_t)HOW_HELD, self, &where);
    };
    placed(SIGN, sign), placed(NUMBER, number), placed(LABEL, label);
    tell(0x6ad0b0, in<void *>(self, LABEL), (uint32_t)PALE);
    tell(0x6ad0b0, in<void *>(self, NUMBER), (uint32_t)WHITE);
}

// ---- 0x576270 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mount_goes_on(uint8_t *self, float time) {   // as fast as its kind goes up, down and before what is in its way, with whoever rides it
    g_repeats_zzzzzzd++;
    enum : uint32_t { ITS_TRAIN = 0x44, TRAINS_RIDE = 0x360, MOUNT_STATE = 0x60, LONG = 0x6c, FAST = 0x70, RIDERS = 0xc0, RIDERS_MANY = 0xc4, RIDER_SIZE = 0x1c, WHERE = 0x130, TURNED = 0x140, AHEAD = 0x160, SLANT = 0x188, FENCES = 0x192, FENCE = 0x194, MOVED_BY = 0x19c, MOVED_TO = 0x1a0, KIND = 0x29c, WANTED = 0x3a4, RIDER_PLACE = 0x30 };
    enum Kind : uint32_t { FASTEST = 0x74, GAINS = 0x78, SLANTS = 0x7c, BRAKES = 0x80 };
    enum State : uint32_t { FALLS = 0x30, IS_DOWN = 0x31, IS_GONE = 0x44 };
    constexpr float STEEP = 0.5f, SLOWEST = 1, SLOWEST_DOWN = 0.5f;
    const auto train = [self] { return other<TRAIN>(self, ITS_TRAIN); };
    train();
    if (in(self, MOUNT_STATE) == IS_GONE) return;
    other<RIDE>(train(), TRAINS_RIDE);
    made_known(called<void *>(0x40a090));
    uint8_t *const kind = in<uint8_t *>(self, KIND);
    const float least = kept((Exact)in<float>(kind, FASTEST) * -2.0f);
    float &fast = in<float>(self, FAST);
    const auto is_down = [self] { return in(self, MOUNT_STATE) == FALLS || in(self, MOUNT_STATE) == IS_DOWN; };
    if (is_down()) {
        if (fast < SLOWEST_DOWN) fast = SLOWEST_DOWN;
    } else {
        float wanted = in<float>(train(), WANTED);
        if (wanted < SLOWEST) wanted = SLOWEST;
        const float slant = __builtin_fabsf(in<float>(self, SLANT));
        const Exact pull = slant < STEEP ? ((Exact)wanted - fast) * in<float>(kind, GAINS) : (Exact)0;
        float gains = kept(pull - (Exact)slant * in<float>(kind, SLANTS));
        if (gains < least) gains = least;
        else if (gains > in<float>(kind, FASTEST)) gains = in<float>(kind, FASTEST);
        const auto brakes = [&](Exact share) { gains = kept(gains - share * in<float>(kind, BRAKES)); };
        const int32_t fences = in<int16_t>(self, FENCES), fence = in<int16_t>(self, FENCE);
        if (fence == fences - 2) brakes(0.5f);
        else if (fence == fences - 1) brakes(1);
        if (in<int32_t>(self, RIDERS_MANY) > 0) {
            uint32_t room[16];
            const uint8_t *const pose = tell<const uint8_t *>(0x50b310, tell<void *>(0x561240, self, 0u), room);
            const Bits rider = in<const Bits>((void *)pose, RIDER_PLACE);
            const auto is_free = [&](float far_off) { return tell<uint8_t>(0x560720, self, &rider, self + AHEAD, far_off) != 0; };
            if (!is_free(kept((Exact)in<float>(self, LONG) + in<float>(self, LONG)))) brakes(1);
            if (!is_free(in<float>(self, LONG))) brakes(1);
            if (!is_free(4)) brakes(1);
        }
        const Exact now = (Exact)gains * time + fast;
        fast = kept(now);
        if (now < SLOWEST) fast = SLOWEST;
    }
    tell(0x56b040, self, time);
    const Bits before = in<Bits>(self, WHERE);
    const uint32_t moved = tell(0x563e20, self, time);
    for (int32_t i = 0; i < in<int32_t>(self, RIDERS_MANY); i++) {
        uint8_t *const rider = other<RIDER>(in<uint8_t *>(self, RIDERS), i * RIDER_SIZE);
        tell(0x526c40, rider, time, self + WHERE, self + TURNED, fast, in(self, MOVED_BY), in(self, MOVED_TO));
    }
    if (!moved) return;
    switch (in(self, MOUNT_STATE)) {
    case FALLS: tell(0x573c00, self, time); break;
    case IS_DOWN: tell(0x573e60, self, time); break;
    default: tell(0x573ef0, self, time, moved, &before); break;
    }
    tell(0x564270, self, time);
}

// ---- 0x76a450 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall animal_seen(uint8_t *self, uint8_t is_told, uint8_t is_moved, uint8_t is_teased, uint8_t is_learnt) {   // the one before a guest: what they say of it, how it makes them feel, what they tell others
    g_repeats_zzzzzzd++;
    enum : uint32_t { ITS_MIND = 0x518, MIND_KIND = 0x1306c44, SEEN_ANIMALS = 0x40, FINDER = 0x13ceee8, SEEKS = 0xf6c5e8, FAME = 0x1106c54, FAME_NOW = 0x48, FAME_SAID = 0x534, HAPPY = 0x4b0, NICE = 0xfa, VERY_NICE = 0xfb };
    enum Animal : uint32_t { TEASED = 0xdc, IS_ANGRY = 0xfc, IS_ILL = 0xfe, WELL = 0x130, TIMES_TEASED = 0x1f0 };
    constexpr float BESIDE = 0, BEFORE = 36, REACH = 40;
    const auto mind = [self] { return other<MIND_KIND>(self, ITS_MIND); };
    uint8_t *const its_mind = mind();
    struct { uint32_t table, unknown4[0x40], none104, none108; uint8_t *found; void *known; } seeks;
    static_assert(offsetof(decltype(seeks), found) == 0x10c);
    seeks.table = SEEKS, seeks.none104 = seeks.none108 = 0, seeks.found = nullptr, seeks.known = its_mind ? its_mind + SEEN_ANIMALS : nullptr;
    const float *const pose = &in<const float>(self, POSE);
    const auto ahead = [&](uint32_t i) { return kept((((Exact)pose[4 + i] + pose[i]) * BESIDE + (Exact)pose[8 + i] * BEFORE) + pose[12 + i]); };
    const Place there = {ahead(0), ahead(1), ahead(2)};
    tell(0xb75820, at<void *>(FINDER), &there, REACH, &seeks);
    uint8_t *const animal = seeks.found;
    if (!animal) return nullptr;
    if (is_told)
        if (const uint32_t what = tell(0x761b30, self, animal)) {
            says(self, what, animal);
            if (what == NICE || what == VERY_NICE) {
                void *const fame = at<void *>(FAME);
                in(self, FAME_SAID) = in(fame ? fame : called<void *>(0x444090), FAME_NOW);
            }
        }
    if (is_moved) {
        const float much = kept(of<Exact>(0xb35450, animal) * 0.067f);
        const Exact well = ((Exact)in<float>(animal, WELL) + in<float>(animal, WELL)) - 1.0f;
        float how = kept(well);
        if (well < 0 && (animal[IS_ILL] || luck() < 0.5f)) how = 0;
        float by = kept((Exact)how * much);
        if (animal[IS_ANGRY]) by = kept((Exact)by * 0.6f);
        tell(0x759690, self, by, 0u);
    }
    if (is_teased) {
        const float happy = in<float>(self, HAPPY), chance = kept((Exact)in<int32_t>(animal, TEASED) * 0.05f);
        if (luck() < chance && ((happy > 1.4f && luck() < 0.05f) || luck() < 0.01f)) {
            const int32_t times = in<int32_t>(animal, TIMES_TEASED);
            const Exact one = luck();
            if ((Exact)times * 0.001f < one) tell(0xb3e440, animal, self);
        }
    }
    if (is_learnt) {
        const auto kind = [animal] { return of(0xb449d0, animal); };
        uint8_t *const knows = mind();
        tell(0x7a3970, knows + SEEN_ANIMALS, kind());
        const uint32_t its = kind();
        tell(0x773330, home_of(self), its);
    }
    return animal;
}

// ---- 0x75b160 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall entrance_goes_on(uint8_t *self, float time) {   // to the gate, in when they can pay, then up to who sells the tickets
    g_repeats_zzzzzzd++;
    enum : uint32_t { ENTERS = 0xd, LEAVES = 0xe, IS_TOO_MUCH = 3, AGE = 0x120, HAS_ENTERED = 0x444, MONEY = 0x44c, PAID = 0x45c, PAID_ENTRY = 0x464, PRICE = 0x114, WAVES = 0xf0, SAYS_CHEAP = 0x4e, FOR_ENTRY = 4 };
    enum Step : uint32_t { BEGINS, TURNS, IS_IN, DONE, WAITS, SEEN };
    enum Market : uint32_t { FLAGS = 0x5c, IS_OPEN = 1, INSIDE = 0x60, OUTSIDE = 0x74, OLD = 0x88, YOUNG = 0x9c, GROWN = 0xb0, ALL = 0x100 };
    bool is_given_up = false;
    const auto enters = [&] {   // whether they are on their way
        void *const object = goes_to(self), *const gate = object ? of<void *>(0x40a140, object) : nullptr;
        if (!gate) return false;
        void *const queue = tell<void *>(0x786ad0, gate, 1.0f, 0.5f), *const square = queue ? of<void *>(0x7089e0, queue) : nullptr;
        if (!square) return false;
        float room[4];
        if (!tell<uint8_t>(0x7c9e60, self, tell<void *>(0x726930, square, room))) return false;
        in(self, STEP) = TURNS;
        in(self, MOTION_TIME) = 0;
        return true;
    };
    const auto pays = [&] {
        if (!(market()[FLAGS] & IS_OPEN)) return false;
        void *const its_market = market();
        const auto sells = [self] { return other<SELLS_KIND>(self, SELLS); };
        if (tell<uint8_t>(0x784840, sells(), its_market)) {   // (a ticket of their own)
            void *const now = market();
            tell(0x784970, sells(), now);
        } else {
            const auto price = [] { return in<int32_t>(the_park(), PRICE); };
            const int32_t much = price();
            if (much > in<int32_t>(self, MONEY)) return false;
            in<int32_t>(self, MONEY) -= much;
            in<int32_t>(self, PAID_ENTRY) += much;
            in<int32_t>(self, PAID) += much;
            if (luck() < 0.01f) says(self, SAYS_CHEAP);
            uint8_t *const park = the_park();
            tell(0x6bce00, park, -in<int32_t>(park, PRICE), (uint32_t)FOR_ENTRY, 0u, 0u);
        }
        in(self, STEP) = IS_IN;
        moves_as(self, WAVES);
        return true;
    };
    if (in(self, STEP) == BEGINS && !enters()) is_given_up = true;
    else {
        if (in(self, STEP) == TURNS) {
            looks(self);
            const uint32_t turned = tell(0x7c4970, self, time);
            if (turned == TURNED_AWAY || (turned == TURNED_TO && !pays())) is_given_up = true;
        }
        if (!is_given_up && in(self, STEP) == IS_IN && motion_is_over(self)) {
            uint8_t *const its = market();
            const auto counted = [its](uint32_t list, float by) {   // (the last of it)
                float &now = in<float *>(its, list)[in<int32_t>(its, list + 4)];
                now = kept((Exact)now + by);
            };
            counted(OUTSIDE, -1);
            counted(INSIDE, 1);
            counted(ALL, 1);
            const uint8_t age = self[AGE];
            self[HAS_ENTERED] = 1;
            if (age == 0) counted(GROWN, 1);
            else if (age == 1) counted(YOUNG, 1);
            else if (age == 2) counted(OLD, 1);
            now_does(self, NOTHING, 0);
            in(self, WAITED) = 0;
        }
    }
    const auto is_at = [self](Step step) { return in(self, STATE) == ENTERS && in(self, STEP) == step; };
    if (is_at(DONE)) {
        ask(self, STANDS_STILL);
        in(self, MOTION_TIME) = 0;
        in(self, STEP) = WAITS;
    }
    if (is_at(WAITS)) {
        void *const home = home_of(self);
        if (!of<uint8_t>(0x774dc0, home)) now_does(self, NOTHING, 0);
        if (of<uint8_t *>(0x772b50, home) == self && of<uint8_t>(0x774e40, home)) {
            if (market()[FLAGS] & IS_OPEN && of<uint8_t>(0x77dec0, home)) {
                in(self, STEP) = SEEN;
                in(self, MOTION) = WAVES;
            } else of(0x774ec0, home);
        } else {
            const float lasts = at<const float>(LASTS + in(self, MOTION) * 4);
            float &gone = in<float>(self, MOTION_TIME);
            if (gone >= lasts) {   // (from its start again)
                const float times = kept(below(kept((Exact)gone / lasts + 0.0001f)));
                gone = kept(gone - (Exact)times * lasts);
                ask(self, STANDS_STILL);
            }
            in(self, MOTION) = in(self, STANDS);
        }
    }
    if (is_at(SEEN) && motion_is_over(self)) of(0x783450, home_of(self));
    if (is_given_up) now_does(self, LEAVES, IS_TOO_MUCH);
}

// ---- 0x76b260 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall show_watched(uint8_t *self, float time) {   // to the seat, stood by it, and what they think of it and buy
    g_repeats_zzzzzzd++;
    enum : uint32_t { STAND = 0x12f0050, SEAT_AT = 0x2b8, WATCHES = 0x200, WAVES = 0xf0, SEEN = 0x538, SEEN_MANY = 0x53c, SEEN_SIZE = 0x20, HAS_BOUGHT = 0x540, SHOWN_NOW = 0x74, NEEDED = 0x58, FLAGS = 0x68, IS_FREE = 1, FOR_GOODS = 0x12 };
    enum Step : uint32_t { BEGINS, STANDS_THERE };
    enum Goods : uint32_t { ITS_KIND = 0xa0, SOLD_AS = 0x28, KINDS = 0x30, PRICE = 0x40, A_DRINK = 1 << 3, A_HAT = 1 << 4, A_TOY = 1 << 5 };
    uint8_t *const stand = goes_to(self, STAND);
    if (stand) tell(0x46c7a0, stand, in(self, SEAT_AT));
    else now_does(self, NOTHING, 0);
    const auto is_at = [self](Step step) { return in(self, STATE) == WATCHES && in(self, STEP) == step; };
    if (is_at(BEGINS)) {
        looks(self);
        Matrix pose;
        tell(0x46c7c0, stand, &pose, in(self, SEAT_AT));
        const float far_off = kept((Exact)time * in<float>(self, SPEED));
        const Bits ahead = *(const Bits *)&pose.all[8], place = *(const Bits *)&pose.all[12];
        if (tell<uint8_t>(0x7c2f40, self, &place, &ahead, far_off)) of(0x7c2f90, self);
        else {
            in<Matrix>(self, POSE) = pose;
            moves_as(self, WAVES);
            in(self, STEP) = STANDS_THERE;
        }
    }
    if (is_at(STANDS_THERE) && motion_is_over(self)) {
        if (!tell<uint8_t>(0x759c10, self, stand)) {
            const int32_t before = in<int32_t>(self, SEEN_MANY), many = before + 1;
            tell(0x76ad90, self + SEEN, many);
            const auto seen = [=] { return in<uint8_t *>(self, SEEN) + before * SEEN_SIZE; };
            refers_to(seen(), stand);
            in(seen(), 0x14) = in(stand, SHOWN_NOW);
            static const uint32_t LIKES[] = {0x18, 0x1c};
            for (const uint32_t like : LIKES) {
                uint8_t *const its = seen();
                in<float>(its, like) = kept(luck());
            }
            const auto likes = [&]() -> float {   // more when they bought something, less when it was too dear
                constexpr float SOME = 0.1f, MUCH = 0.2f;
                if (many < of<int32_t>(0x46c1c0, stand) || self[HAS_BOUGHT]) return SOME;
                uint8_t *const goods = of<uint8_t *>(0x46d850, stand);
                if (!goods) return SOME;
                void *const kind = in<void *>(goods, ITS_KIND);
                const uint32_t kinds = in(kind, KINDS), which = kinds & A_DRINK ? 0 : kinds & A_HAT ? 5 : in(kind, SOLD_AS) & A_TOY ? 1 : 2;
                const int32_t price = in<int32_t>(kind, PRICE);
                uint8_t *const park = the_park();
                if (price > 0 && in<int32_t>(park, NEEDED) < price && !(park[FLAGS] & IS_FREE)) return -SOME;
                const auto sells = [self] { return other<SELLS_KIND>(self, SELLS); };
                if (!tell<uint8_t>(0x7861d0, sells(), which, 1u, 1u, 0u)) return SOME;
                paid(price, FOR_GOODS);
                tell(0x783e40, sells(), which, goods);
                self[HAS_BOUGHT] = 1;
                return MUCH;
            };
            mood_moved(self, likes());
        }
        now_does(self, NOTHING, 0);
    }
    if (in(self, STATE) != NOTHING) return;
    in(self, WAITED) = 0;
    stands_still(self);
}

// ---- 0x762a10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall guest_made_whole(uint8_t *self) {   // what was not known of them when they were read or made, by luck
    g_repeats_zzzzzzd++;
    enum : uint32_t { ITS_MIND = 0x518, MIND_KIND = 0x1306c44, MIND_REFERENCE = 0xf6c750, STAYS = 0x414, HAS_STAYED = 0x424, HOLDS = 0x4f0, TRAVELS_WITH = 0x1306920, IS_LEFT = 0xe4, SIZE = 0x4e8, LOOK_BITS = 0x2a8, IS_SHY = 0x404, IS_BOLD = 0x405, WAITS_IN = 0x428, WAITS_OUT = 0x42c, STEADY = 0x430, IS_READY = 0x434, SPENDS = 0x438, KEEPS = 0x43c };
    enum : uint32_t { TASTE = 0x440, HAS_ENTERED = 0x444, THRILL = 0x508, NEXT_LOOK = 0x50c, LOOKED = 0x510, LAST_SEEN = 0x54c, NUMBER = 0x580, SITS_ON = 0x13112f0, BECOMES_LOST = 0x150 };
    enum State : uint32_t { ENTERS = 0xd, LEAVES = 0xe, RIDES = 0x10, IS_SEATED = 0x11, IS_CARRIED = 0x15 };
    const auto mind = [self] { return other<MIND_KIND>(self, ITS_MIND); };
    if (!mind()) keeps_as(self + ITS_MIND, 0x75ab70, MIND_REFERENCE, made_new(0x50, 0x7a3b00, 0u, 0u, 0u));
    made_known(mind());
    const auto is_unknown = [self](uint32_t what) { return in(self, what) == NONE_YET; };
    if (is_unknown(STAYS)) {
        const uint32_t day = day_length();
        const Exact chance = luck();
        in<float>(self, STAYS) = in<float>(self, HAS_STAYED) = kept((Exact) * (const float *)&day * 0.0066666668f * chance);
    }
    const auto travels = [self] { return part_of(&in(self, HOLDS), TRAVELS_WITH); };
    if (void *const its = travels())
        if (!in(its, IS_LEFT) && in(self, STATE) == RIDES && in<int32_t>(self, STEP) >= 3 && in<int32_t>(self, STEP) <= 6) now_does(self, NOTHING, 0);
    if (!(in<float>(self, SIZE) >= 0 && in<float>(self, SIZE) < 10.0f)) in(self, SIZE) = ONE;
    if (const uint32_t bits = in(self, LOOK_BITS); bits != ~0u) {
        self[IS_SHY] = bits >> 29 & 1;
        self[IS_BOLD] = bits >> 30 & 1;
    }
    of(0x7cd9b0, self);
    if (is_unknown(MOOD)) of(0x7594e0, self);
    if (is_unknown(OTHER_MOOD)) in(self, OTHER_MOOD) = in(self, MOOD);
    if (is_unknown(WAITS_IN)) of(0x759570, self);
    if (is_unknown(WAITS_OUT)) of(0x7595f0, self);
    if (is_unknown(STEADY)) in<float>(self, STEADY) = kept(luck() * 0.2f);
    if (is_unknown(KEEPS)) {
        constexpr float MOST = 4;
        const Exact chance = luck() * 7.0f;
        in<float>(self, KEEPS) = kept(chance);
        if (chance > MOST) {
            in<float>(self, KEEPS) = MOST;
            in<float>(self, SPENDS) = kept(chance + chance);
        } else in<float>(self, SPENDS) = kept(chance + 3.0f);
        in(self, IS_READY) = 1;
    }
    constexpr float MOST_SPENT = 14, LEAST_THRILL = 0.1f, MOST_THRILL = 0.9f;
    if (in<float>(self, SPENDS) > MOST_SPENT) in<float>(self, SPENDS) = MOST_SPENT;
    if (in<int32_t>(self, TASTE) < 0) {
        static const uint8_t TASTES[8] = {0, 1, 1, 2, 2, 2, 3, 3};
        in(self, TASTE) = TASTES[called(0x4751e0) & 7];
    }
    const float thrill = kept(luck());
    in<float>(self, THRILL) = thrill < LEAST_THRILL ? LEAST_THRILL : thrill > MOST_THRILL ? MOST_THRILL : thrill;
    const Exact next = luck() * 1.5f;
    in(self, LOOKED) = 0;
    in<float>(self, NEXT_LOOK) = kept(next);
    of(0x758500, self + GUEST_OF);
    if (in(self, STATE) == IS_SEATED)
        if (uint8_t *const seat = goes_to(self, SITS_ON)) {
            made_known(seat);
            of(0x8b6e60, seat);
        }
    if (!self[HAS_ENTERED]) {
        if (travels()) {
            const auto is_known = [self](uint32_t where) { return tell<uint8_t>(where, home_of(self), self) != 0; };
            if (!is_known(0x7731c0) && !is_known(0x772f40)) of(0x77fa10, home_of(self));
        } else if (in(self, STATE) != ENTERS && in(self, STATE) != LEAVES) ask(self, BECOMES_LOST);
    }
    if (in(self, NUMBER) == ~0u) {
        if (!at(PEOPLE)) made_new(0xe4, 0x7b6180, 0u);   // (they keep themselves)
        tell(0x7b6790, at<void *>(PEOPLE), self);
    }
    if (in(self, STATE) != IS_CARRIED) return;
    in(self, LAST_SEEN) = 0;
    now_does(self, NOTHING, 0);
    in(self, WAITED) = 0;
    of(0x7cadd0, self);
}

// ---- 0x7de4d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mending_ends(uint8_t *self, float time) {   // out of the seat, along the way down, on to the next ride to be mended
    g_repeats_zzzzzzd++;
    enum : uint32_t { RIDE_KIND = 0x12f51b4, ENDS = 9, FALLS = 2, FALLS_FAR = 0x103, ITS_SEAT = 0x2bc, SEAT_CAR = 0x58, SEAT_POSE = 0x70, IS_CLOSED = 0x13c, MENDED = 0x134, NEXT = 0xf8, WAY = 0x198, WAY_AT = 0x1a0, SIZE = 0x100, FACING = 0x110, JOBS = 0x270, JOBS_MANY = 0x274, JOB_SIZE = 0x1c, CAR_BODY = 0x40, CAR_WAY = 0x24, WIDE = 0x14, DEEP = 0x18 };
    enum Step : uint32_t { GETS_OUT, WALKS = 2 };
    constexpr float QUARTER_ROUND = 1.5707964f, FALLS_BY = 3;
    uint8_t *const ride = goes_to(self, RIDE_KIND);
    const auto stops = [self] {
        now_does(self, NOTHING, 0);
        in(self, WAITED) = 0;
    };
    if (!ride) {
        now_does(self, NOTHING, 0);
        return;
    }
    const auto place = [self] { return in<Place>(self, POSE + 0x30); };
    if (in(self, STATE) != ENDS) return;
    if (in(self, STEP) == GETS_OUT) {
        const auto seat = [self] { return other<SEAT>(self, ITS_SEAT); };
        uint32_t car = 0;
        if (seat()) {
            car = ask(seat(), SEAT_CAR);
            in<Matrix>(self, POSE) = in<Matrix>(seat(), SEAT_POSE);
        }
        const Place here = place();
        const uint8_t *const grid = grid_known();
        const auto middle = [grid](float where, uint32_t size) {
            const float one = in<const float>((void *)grid, size);
            return ((Exact)kept(below(kept((Exact)where / one))) + 0.5f) * one;
        };
        const float x = kept(middle(here.x, WIDE));
        const Exact z = middle(here.z, DEEP);
        const float *const size = &in<const float>(self, SIZE);
        const Place to = {kept((Exact)x + size[0]), kept((Exact)here.y + size[1]), kept(z + size[2])};
        tell(0x7e5110, self + WAY, 1u);
        *(Bits *)in<void *>(self, WAY) = *(const Bits *)&to;
        in<uint16_t>(self, WAY_AT) = 0;
        const auto body = [&] { return tell<uint8_t *>(0x531730, ride, car); };
        if (body()) in<float>(self, FACING) = kept((Exact)(3 - ask<int32_t>(body() + CAR_BODY, CAR_WAY)) * QUARTER_ROUND);
        if (ask<uint8_t>(ride, IS_CLOSED)) {
            ask(self, MENDED, ride);
            now_does(self, FALLS_FAR, 0);
        } else in(self, STEP) = WALKS;
    }
    if (in(self, STATE) != ENDS) return;
    if (in(self, STEP) == WALKS) {
        looks(self);
        const float far_off = kept((Exact)time * in<float>(self, SPEED));
        if (!tell<uint8_t>(0x7c2ac0, self, in<uint8_t *>(self, WAY) + in<int16_t>(self, WAY_AT) * 16, far_off)) {
            of(0x7c2f90, self);
            stops();
            ask(self, MENDED, ride);
            if (const int32_t many = in<int32_t>(self, JOBS_MANY)) {
                const int32_t last = many - 1;
                if (in<void *>(in<void *>(in<uint8_t *>(self, JOBS), last * JOB_SIZE + 4), OBJECT) == ride) {
                    tell(0x7dc830, self + JOBS, last);
                    if (last > 0) ask(self, NEXT);
                    else stops();
                } else tell(0x7dc790, self + JOBS, 0u);
            }
        } else {
            void *const grid = grid_known();
            const Place here = place();
            const Exact ground = ((Exact(__fastcall *)(const Place *, uint32_t, void *))0x7c22e0)(&here, called(0x40a010), grid);
            const Exact falls_to = in<float>(self, POSE + 0x34) - (Exact)time * FALLS_BY;
            if (ground < falls_to) {
                now_does(self, FALLS, 0);
                if (void *const guest = of<void *>(0x4712b0, self)) tell(0x759690, guest, -0.2f, 0u);
            } else in<float>(self, POSE + 0x34) = kept(ground);
        }
    }
    if (in(self, STATE) == ENDS && in(self, STEP) > WALKS) stops();
}

// ---- 0x769780 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall goods_bought(uint8_t *self, void *from, uint8_t *stall, uint8_t *sold, uint8_t *is_given) {   // when they want it and can pay; what they wear then, and what the stall thinks of it
    g_repeats_zzzzzzd++;
    enum : uint32_t { AGE_LOOK = 0x121, WEARS = 0xc5, COUNTS = 0x470, SAYS_CHEAP = 0x4e, LAST_SOLD = 0x40, STALL_BODY = 0x140, IS_OLD = 0x3c };
    enum Sold : uint32_t { ITS_KIND = 0x9c, FLAGS = 0x28, A_FOOD = 1 << 0, A_DRINK = 1 << 1, IS_FREE = 1 << 3, IS_GIFT = 1 << 6, A_SOUVENIR = 1 << 9 };
    enum Goods : uint32_t { NOT_FRESH = 0x9c, GOODS_KIND = 0xa0, NUMBER = 0xa8, IS_WORN = 1 << 17, IS_SHIRT = 1 << 19 };
    struct Wants { uint8_t has_ticket, unused[3]; uint32_t says; float mood; uint32_t which; } wants;
    *is_given = 0;
    const bool is_wanted = tell<uint8_t>(0x75fa30, self, from, stall, sold, &wants) != 0;
    if (wants.says) says(self, wants.says, sold, stall);
    mood_moved(self, wants.mood);
    if (!is_wanted) return false;
    const auto flags = [sold] { return in(in<void *>(sold, ITS_KIND), FLAGS); };
    const bool is_paid_not = of<Exact>(0xa32200, sold) > 0 || of<Exact>(0xa32320, sold) > 0 || flags() & (IS_GIFT | IS_FREE);
    const auto sells = [self] { return other<SELLS_KIND>(self, SELLS); };
    if (!tell<uint8_t>(0x7861d0, sells(), wants.which, 1u, (uint32_t)is_paid_not, 0u)) return false;
    uint8_t *const goods = tell<uint8_t *>(0xa33800, sold, (uint32_t)self[AGE_LOOK]);
    const auto kind = [goods] { return in<void *>(goods, GOODS_KIND); };
    if (in(kind(), FLAGS) & IS_SHIRT) {
        struct Worn { Block other_name; uint32_t other_number; Block name; uint32_t number; };   // (the texts are let go by who takes them)
        const uint32_t number = in(goods, NUMBER);
        Worn worn;
        worn.number = number;
        tell(0x75a6a0, kind(), &worn.name, (uint32_t)self[AGE_LOOK]);
        worn.other_number = in(goods, NUMBER);
        tell(0x75a5d0, kind(), &worn.other_name, (uint32_t)self[AGE_LOOK]);
        tell(0x761610, self, worn.other_name, worn.other_number, worn.name, worn.number);
    }
    if (in(kind(), FLAGS) & IS_WORN) self[WEARS] = goods[NUMBER];
    tell(0x783e40, sells(), wants.which, goods);
    if (wants.has_ticket) {
        tell(0x784970, sells(), stall);
        *is_given = 1;
    } else {
        const uint32_t what = flags() & A_DRINK ? 2 : flags() & A_FOOD ? 1 : 4;
        tell(0x758590, self + GUEST_OF, of(0xa301b0, sold), what);
        if (luck() < 0.01f) says(self, SAYS_CHEAP);
    }
    const uint32_t its = flags();
    if (its & A_FOOD) in(self, COUNTS)++;
    else if (its & A_DRINK) in(self, COUNTS + 4)++;
    else if (its & A_SOUVENIR) in(self, COUNTS + 8)++;
    if (flags() & (A_FOOD | A_DRINK)) {
        if (ask<uint8_t>(stall + STALL_BODY, IS_OLD)) goods[NOT_FRESH] = 1;
        in(sells(), LAST_SOLD) = wants.which;
    }
    int32_t well = 100;
    if (!*is_given) {
        const uint32_t day = day_length();
        const int32_t price = of<int32_t>(0xa301b0, sold);
        well = 80 - price + tell<int32_t>(0xa339e0, sold, day);
    }
    tell(0x4bf110, stall, well);
    return true;
}

// ---- 0xb2de20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall nest_looked_for(uint8_t *self, uint8_t *animal) {   // the middle of its square, when that lies well; else where the animal is
    g_repeats_zzzzzzd++;
    enum : uint32_t { WHERE = 0x80, HERD = 0x90, SQUARE = 0x94, SQUARE_KIND = 0x13d0680, SQUARE_REFERENCE = 0xf98d60, NUMBER = 0xb0, IS_FOUND = 0xb4, IS_ASKED = 0xb5, IS_DONE = 0xb6, FINDER = 0x13d0038, ANIMAL_PLACE = 0x30, KIND_OF = 0xe4, WIDE = 0x10 };
    enum Finds : uint32_t { FINDS = 0, FROM = 0x14, TOWARDS = 0x18, AS_WIDE = 0x1c, FOR_NEST = 0x14 };
    enum Squares : uint32_t { ACROSS = 0x64, ALONG = 0x68, ALL = 0x6c, ONE_SIZE = 0x18 };
    uint8_t *const grid = grid_there();
    const uint8_t *const zoo = called<const uint8_t *>(0x491140);
    void *finder = at<void *>(FINDER);
    if (!finder) finder = called<void *>(0xb79110);
    const Bits place = in<const Bits>(of<void *>(0xb448b0, animal), ANIMAL_PLACE);
    uint8_t x, z;
    tell(0x8bcc90, grid, place.x, place.z, &x, &z);
    const auto of_zoo = [zoo](uint32_t what) { return in<int32_t>((void *)zoo, what); };
    int32_t group = -1;
    if (x < of_zoo(ACROSS) && z < of_zoo(ALONG)) group = *(const int32_t *)(in<const uint8_t *>((void *)zoo, ALL) + (of_zoo(ACROSS) * z + x) * ONE_SIZE);
    int32_t number;
    void *const found = ((void *(__fastcall *)(int32_t, int32_t *))0xbaf790)(group, &number);
    keeps_as(self + SQUARE, 0xb2d370, SQUARE_REFERENCE, found);
    const auto square = [self] { return other<SQUARE_KIND>(self, SQUARE); };
    if (square()) {
        uint32_t square_x, square_z;
        tell(0xbad250, square(), number, &square_x, &square_z);
        struct Corner { Place its; uint32_t none; } corners[4];
        for (uint32_t i = 0; i < 4; i++) {
            corners[i].none = NO_NUMBER;
            tell(0x8c0100, grid, &corners[i], square_x, square_z, i);
        }
        const auto between = [&](uint32_t a, uint32_t b, float Place::*axis) { return (Exact)(corners[a].its.*axis) + corners[b].its.*axis; };
        const Exact near_y = between(1, 0, &Place::y) * 0.5f, far_y = between(3, 2, &Place::y) * 0.5f;
        const Exact near_z = (Exact)kept(between(1, 0, &Place::z)) * 0.5f, far_z = (Exact)kept(between(3, 2, &Place::z)) * 0.5f;
        const float x_sum = kept((Exact)kept(between(3, 2, &Place::x) * 0.5f) + kept(between(1, 0, &Place::x) * 0.5f)), y_sum = kept(far_y + near_y);
        const Place middle = {kept((Exact)x_sum * 0.5f), kept((Exact)y_sum * 0.5f), kept(((Exact)kept(far_z) + near_z) * 0.5f)};
        ask(finder, FROM, &middle);
        float room[4];
        ask(finder, TOWARDS, tell<void *>(0xb354d0, animal, room));
        constexpr float WIDEST = 1.5f;
        float wide = kept((Exact)in<float>(in<void *>(of<void *>(0xb44910, animal), KIND_OF), WIDE) * 0.33333f);
        wide = wide > 0 ? wide : 0;
        ask(finder, AS_WIDE, wide < WIDEST ? wide : WIDEST);
        in<Place>(self, WHERE) = middle;
        if (ask<uint8_t>(finder, FINDS, (uint32_t)x, (uint32_t)z, (uint32_t)FOR_NEST, in(self, HERD), 1u)) {
            self[IS_FOUND] = 1;
            in<int32_t>(self, NUMBER) = number;
        } else {
            tell(0xbad230, square(), number);
            self[IS_FOUND] = 0;
            in<Bits>(self, WHERE) = place;
        }
    } else in<Bits>(self, WHERE) = place;
    self[IS_ASKED] = 1;
    self[IS_DONE] = 0;
}

// ---- 0x68e3c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall choices_shown(uint8_t *self) {   // going pale after a while: those that there is room for, the one chosen, and which of how many it is
    g_repeats_zzzzzzd++;
    enum : uint32_t { LEFT = 0x7c, TOP = 0x80, RIGHT = 0x84, BOTTOM = 0x88, CLEAR = 0xc4, TEXTS = 0xe8, MANY = 0xec, CHOSEN = 0xf0, SINCE = 0xf4, FIRST = 0x100, SHOWN_MANY = 0x104, HAS_FOOT = 0x118, FONT = 0x12ff5ec, HOW_WRITTEN = 0x1301e2c, DARK = 0x99, PALE = 0xccccff };
    constexpr float SHOWN_FOR = 3.2f, PALES = 6.6666665f, ROW = 18, MARGIN = 2, FOOT_HIGH = 19, FOOT_MIDDLE = 20, FOOT_LOW = 22;
    float clear = kept(((Exact)SHOWN_FOR - in<float>(self, SINCE)) * PALES);
    clear = clear > 1.0f ? 1 : clear;
    clear = clear > 0 ? clear : 0;
    const uint32_t faded = (uint32_t)whole((Exact)clear * 255.0f) << 24;
    in<float>(self, CLEAR) = clear;
    const uint32_t dark = faded | DARK, pale = faded | PALE;
    tell(0x6ad0b0, self, pale);
    of(0x6ace50, self);
    const auto wide = [self] { return (Exact)in<float>(self, RIGHT) - in<float>(self, LEFT); };
    const auto written = [&](const Rect &where, const Block *text, const uint32_t &colour) {
        const uint32_t how = at(HOW_WRITTEN), font = at(FONT);
        tell(0x695220, writer_there(), &where, text, &colour, font, how, how, 0u, 0u, 0u, 0u);
    };
    for (int32_t i = 0; i < in<int32_t>(self, SHOWN_MANY); i++) {
        const int32_t its = in<int32_t>(self, FIRST) + i;
        if (its >= in<int32_t>(self, MANY)) continue;
        const bool is_chosen = in<int32_t>(self, CHOSEN) == its;
        const Exact right = wide() - 4.0f, top = (((Exact)in<float>(self, BOTTOM) - in<float>(self, TOP)) - MARGIN) - (Exact)(i + 1) * ROW;
        const Rect where = {MARGIN, kept(top), kept(right + MARGIN), kept(top + ROW)};
        if (is_chosen) tell(0x694e90, writer_there(), &where, &dark);
        written(where, in<const Block *>(self, TEXTS) + its, is_chosen ? pale : dark);
    }
    if (in(self, HAS_FOOT) != 1) return;
    {
        const Rect line = {0, FOOT_HIGH, kept(wide()), FOOT_LOW};
        struct Point { float x, y; } *const points = tell<Point *>(0x695e80, writer_there(), &line, 5u, &dark);
        points[0] = {0, FOOT_LOW};
        points[1] = {kept(wide()), FOOT_LOW};
        points[2] = {kept(wide()), FOOT_MIDDLE};
        points[3] = {1, FOOT_MIDDLE};
        points[4] = {1, FOOT_LOW};
    }
    Text text;
    {
        Text all, now, start;
        const Block *const many = numbered(&all.block, in<int32_t>(self, MANY));
        const Block *const which = numbered(&now.block, in<int32_t>(self, CHOSEN) + 1);
        joined(*joined(*which, &start.block, "/"), &text.block, *many);
        let_go(start.handed_over());
        let_go(now.handed_over());
        let_go(all.handed_over());
    }
    const Rect where = {0, MARGIN, kept(wide()), FOOT_MIDDLE};
    written(where, &text.block, dark);
}

// ---- 0x849f70 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall scenery_cost(uint8_t *self, uint8_t *as) {   // its own, and the more the higher it stands above the ground
    g_repeats_zzzzzzd++;
    enum : uint32_t { SHOWN = 4, PLACED_AT = 0x20, HIGH = 0x2c, BODY = 0x40, NAME = 0xbc, SHAPE = 0xcc, STANDS_AS = 0x6f4, IS_ON_GROUND = 0x40, HIGH_COST = 0xcc, OWN_HIGH_COST = 0xc0, WIDE = 0x10, DEEP = 0x14, SQUARES = 0x18 };
    struct Square { uint8_t flags, unused[3]; int32_t high; uint32_t unknown8[3]; };
    struct Ground { float corners[4]; uint32_t unknown10[2]; };
    static_assert(sizeof(Square) == 0x14 && sizeof(Ground) == 0x18);
    enum : uint32_t { ACROSS = 4, ALONG = 5, GROUND = 0x24, IS_USED = 1 };
    constexpr float STEP_HIGH = 1;
    const auto shown = [self] { return other<DISPLAY>(self, SHOWN); };
    if (!shown()) return 0;
    int32_t cost;
    if (as) {
        const Block name = in<Block>(shown(), NAME);
        name->holders++;   // (it lets that go)
        cost = tell<int32_t>(0xbb47d0, in<void *>(as, STANDS_AS), name);
    } else cost = ask<int32_t>(shown() + BODY, 0);
    const uint8_t *const land = grid_there();
    int32_t each;
    if (as) {
        void *const stands = in<void *>(as, STANDS_AS);
        each = in<int32_t>(stands, HIGH_COST);
        if (in(stands, IS_ON_GROUND)) return cost;
    } else each = in<int32_t>(in<void *>(shown(), SHAPE), OWN_HIGH_COST);
    if (each <= 0) return cost;
    uint8_t *const shape = in<uint8_t *>(shown(), SHAPE);
    float sum = 0;
    for (int32_t z = 0; z < in<int32_t>(shape, DEEP); z++)
        for (int32_t x = 0; x < in<int32_t>(shape, WIDE); x++) {
            const auto square = [=]() -> const Square & { return in<const Square *>(shape, SQUARES)[in<int32_t>(shape, WIDE) * z + x]; };
            if (!(square().flags & IS_USED)) continue;
            int32_t its_x, its_z;
            tell(0x828560, self + PLACED_AT, x, z, &its_x, &its_z);
            Exact high = 0;
            const int32_t across = land[ACROSS];
            if (its_x >= 0 && its_x < across && its_z >= 0 && its_z < land[ALONG]) {
                const float *const c = in<const Ground *>((void *)land, GROUND)[(its_z & 0xff) * across + (its_x & 0xff)].corners;
                high = ((((Exact)c[0] + c[1]) + c[2]) + c[3]) * 0.25f;
            }
            const float steps = kept(below(kept(high / STEP_HIGH)));
            sum = kept((((Exact)in<int32_t>(self, HIGH) - (Exact)steps * STEP_HIGH) + square().high) + sum);
        }
    if (!(sum > 0)) return cost;
    return cost + whole(kept(((Exact)sum * 0.5f * each) * 0.5f));
}

// ---- 0x798be0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall watering_goes_on(uint8_t *self, float time) {   // up to the plants, the can out, watered until they are well, the can away
    g_repeats_zzzzzzd++;
    enum : uint32_t { PLANTS = 0x13112c4, IS_WANTED = 0x64, WHERE = 0x70, WATERS = 0x10, WATERED = 0x504, CAN = 0x51c, WATERING = 0xc7, PLACE_AT = 0x120 };
    enum Step : uint32_t { BEGINS, TURNS, WALKS, NEARS, STEPS_BACK, POURS, ENDS, DONE };
    uint8_t *const plants = goes_to(self, PLANTS);
    if (!plants || in(plants, IS_WANTED) != 1) in(self, STATE) = NOTHING;
    const auto is_at = [self](Step step) { return in(self, STATE) == WATERS && in(self, STEP) == step; };
    const auto given_up = [&] { in(self, STATE) = in(plants, IS_WANTED) = 0; };
    const auto moves_on = [self](Step step) {
        in(self, STEP) = step;
        in(self, MOTION) = 0;
        ask(self, MOVES);
    };
    const auto twice = kept((Exact)time + time);
    if (is_at(BEGINS)) {
        if (tell<uint8_t>(0x7c9e60, self, plants + WHERE)) {
            in(self, STATE) = WATERS;
            moves_on(TURNS);
        } else given_up();
    }
    if (is_at(TURNS)) {
        in(self, MOTION) = 0;
        const uint32_t turned = tell(0x7c4970, self, time);
        if (turned == TURNED_AWAY) given_up();
        else if (turned == TURNED_TO) {
            in(self, STEP) = WALKS;
            stands_still(self);
        }
    }
    if (is_at(WALKS) && !tell<uint8_t>(0x7c6280, self, plants + WHERE, twice, 0u)) moves_on(NEARS);
    if (is_at(NEARS)) {
        in(self, MOTION) = 0;
        if (!tell<uint8_t>(0x7c2970, self, plants + WHERE, kept((Exact)time * in<float>(self, SPEED)), 0.75f)) {
            in(self, STEP) = STEPS_BACK;
            stands_still(self);
            const Text name(wide_text("WaterCan"));
            tell(0x7975c0, self, of(0x754540, &name.block));
        }
    }
    if (is_at(STEPS_BACK)) {
        const Bits to = in<Bits>(of<void *>(0x833850, plants), PLACE_AT);
        if (!tell<uint8_t>(0x7c6280, self, &to, twice, 0u)) {
            in(self, STEP) = POURS;
            moves_as(self, WATERING);
            ask(self, MOVES);
        }
    }
    if (is_at(POURS) && tell<uint8_t>(0x8b4500, plants, kept((Exact)time * 300.0f))) {
        in(plants, IS_WANTED) = 0;
        in(self, WATERED)++;
        stands_still(self);
        in(self, STEP) = ENDS;
        tell(0x7975c0, self, 0u);
        now_does(self, NOTHING, 0);
    }
    if (is_at(ENDS)) moves_on(DONE);
    if (is_at(DONE)) in(self, MOTION) = in(self, STATE) = NOTHING;
    if (in(self, STATE) != NOTHING) return;
    in(self, WAITED) = 0;
    deleted(in<void *>(self, CAN));
    in(self, CAN) = 0;
}

// ---- 0x79d920 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall litter_dropped(uint8_t *self) {   // its shape a little above the ground, the square that it lies on, and that told of it
    g_repeats_zzzzzzd++;
    enum : uint32_t { ALL = 0x1306bc8, NUMBER = 0xa0, KIND = 0xa4, SHOWN = 0xac, SQUARE_X = 0xb8, SQUARE_Z = 0xb9, LIES = 0xd0, SQUARE = 0xd4, SQUARE_KIND = 0x13063bc, SHAPES = 0x54, SHAPE_KIND = 0x15, IS_LIT = 0x14, SWEEPER = 0x1306bb0 };
    enum Shown : uint32_t { SHOWN_TIME = 0x20, SHOWN_AS = 0x24, WHEN_SEEN = 0x34, WHOSE = 0x38, SEEN = 0x79afd0 };
    constexpr float ABOVE = 0.05f, NEAR_ENOUGH = 2;
    in(self, NUMBER) = tell(0xcdee80, (void *)(uintptr_t)ALL, self);
    if (void *const kind = of<void *>(0x79d4f0, in<void *>(self, KIND))) {
        void *shape = nullptr;
        if (void *const room = memory(0x190)) shape = tell<void *>(0x86d3a0, room, *in<const uint32_t *>(kind, SHAPES), (uint32_t)SHAPE_KIND, 0u, 0u, 0u, 0u, 0u);
        const uint32_t *const own = &in(self, POSE);
        const float high = kept((Exact)in<float>(self, POSE + 4) + ABOVE);
        Matrix pose;
        for (uint32_t r = 0; r < 4; r++) {   // (where it is comes last there)
            memcpy(&pose.all[r * 4], own + (r + 1) % 4 * 4, sizeof(Bits));
            pose.all[r * 4 + 3] = r == 3 ? ONE : 0;
        }
        memcpy(&pose.all[13], &high, sizeof(high));
        tell(0x869400, shape, &pose);
        if (!(((uint8_t *)shape)[IS_LIT] & 1)) tell(0x861050, shape, 1u);
        void *const shown = made_new(0x48, 0x86df00, shape, 0u, 0u);
        in<void *>(self, SHOWN) = shown;
        in(shown, SHOWN_TIME) = 0;
        in(shown, SHOWN_AS) = 4;
        in(shown, WHEN_SEEN) = SEEN;
        in<void *>(shown, WHOSE) = self;
    }
    const Bits place = in<Bits>(self, POSE);
    tell(0x8bcc90, grid_there(), place.x, place.z, self + SQUARE_X, self + SQUARE_Z);
    const auto square = [self] { return other<SQUARE_KIND>(self, SQUARE); };
    if (!square()) {
        float high;
        void *const found = tell<void *>(0x71b370, one_of(MAP, 0xd0, 0x7232c0), self + POSE, &high);
        if (found && __builtin_fabsl((Exact)high - in<float>(self, POSE + 4)) < NEAR_ENOUGH) {
            const Referring its(0x7623a0, found);
            tell(0x75ae10, self + SQUARE, its.words);
        }
    }
    if (square()) {
        void *const room = memory(0x20);
        in(self, LIES) = room ? tell(0x79ae90, room, 0u, self, square()) : 0;
    }
    of(0x79c2e0, self);
    if (!at(SWEEPER)) {
        void *const its = made_new(0xc, 0x79b340, 0u);
        at<void *>(SWEEPER) = its;
    }
}

// ---- 0xa36c90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall icon_put(uint8_t *self, uint8_t *from, const float *where) {   // on the page or on what it is taken from, with its picture and what it says
    g_repeats_zzzzzzd++;
    enum : uint32_t { FROM = 0x12c, ICON = 0x130, LIST = 0x11c, PAGE = 0x128, CHOSEN = 0x134, IS_MOVED = 0x148, NAMES = 0x13428a4, WHOLE_PAGE = 0x12f83f0, LEFT = 0x7c, TOP = 0x80, RIGHT = 0x84, BOTTOM = 0x88, AT_LEFT = 0x8c, AT_TOP = 0x90, TIPS = 0xdc, HOW_HELD = 4, STOPS = 0x4000000, PICTURE = 0x14 };
    constexpr float FAR_OFF = 100, SMALL = 16, BESIDE = 8;
    in<uint8_t *>(self, FROM) = from;
    if (from) of(0x6b1670, from);
    void *icon = nullptr;
    if (void *const room = memory(0xd4)) {
        const Text kind(wide_text("Plip"));
        Text name;
        const uint32_t names = at(NAMES);
        icon = tell<void *>(0x6af7e0, room, 0u, tell(0x6a39d0, &name.block, &kind.block, self, names));
    }
    in<void *>(self, ICON) = icon;
    const auto its = [self] { return in<uint8_t *>(self, ICON); };
    {
        const Exact wide = (Exact)in<float>(its(), RIGHT) - in<float>(its(), LEFT), high = (Exact)in<float>(its(), BOTTOM) - in<float>(its(), TOP);
        const Rect hidden = {-FAR_OFF, -FAR_OFF, kept(wide - FAR_OFF), kept(high - FAR_OFF)};
        tell(0x6b1640, its(), (uint32_t)HOW_HELD, at(WHOLE_PAGE), &hidden);
        const float left = in<float>(its(), LEFT), top = in<float>(its(), TOP);
        const Rect small = {left, top, kept((Exact)left + SMALL), kept((Exact)top + SMALL)};
        tell(0x6afaf0, its(), &small);
    }
    in(self, IS_MOVED) = 0;
    const auto tip_at = [&](void *page, float x, float y) {   // (that far on the page)
        void *const room = memory(0x268);
        if (!room) return;
        struct Edges { uint32_t words[5]; Edges(uint32_t how) { tell(0xbd1940, words, how, 0u, 0u, 0u); } } none(0), stops(STOPS);
        float corner[2];
        const float *const page_at = tell<const float *>(0x6ad560, page, corner);
        const float there[] = {kept((Exact)x + page_at[0]), kept((Exact)y + page_at[1])};
        tell(0x683060, room, 0u, 0u, self + TIPS, there, 1u, stops.words, none.words);
    };
    if (from) {
        tell(0x6b01e0, its(), in(in<void *>(in<void *>(from, 0x100), 0x9c), PICTURE), 0u);
        uint8_t *const page = in<uint8_t *>(self, PAGE);
        tip_at(page, kept(((Exact)where[0] - BESIDE) + in<float>(page, AT_LEFT)), kept((Exact)in<float>(from, TOP) + in<float>(page, AT_TOP)));
    } else {
        void *const list = in<void *>(in<void *>(self, LIST), 0x1cc);
        const int32_t chosen = in<int32_t>(self, CHOSEN);
        void *const *const row = chosen < in<int32_t>(list, 4) ? (void *const *)(in<uint8_t *>(list, 8) + chosen * 8) : nullptr;
        tell(0x6b01e0, its(), in(*row, PICTURE), 0u);
        tip_at(self, kept((Exact)where[0] + in<float>(self, AT_LEFT)), kept((Exact)in<float>(self, AT_TOP) + where[1]));
    }
}

// ---- 0x7aa230 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall inspection_goes_on(uint8_t *self, float time) {   // up to what is looked over, a while before it, and what is said of how it is
    g_repeats_zzzzzzd++;
    enum : uint32_t { LOOKED_OVER = 0x130a8a0, WITH_ENTRANCES = 0x13064a0, ENTRANCES = 0x52c, INSPECTS = 0xe, WHERE = 0x80, LOOKS_FOR = 0x528, SQUARE_OF = 0x68, HOW_CLEAN = 0x30, HOW_WHOLE = 0x34, SAYS_CLEAN = 0x95, SAYS_BROKEN = 0x96, TOLD_DIRTY = 0x11, TOLD_WHOLE = 0x12 };
    enum Step : uint32_t { BEGINS, TURNS, LOOKS = 3 };
    constexpr float NEAR_ENOUGH = 6, LONG = 10;
    if (!goes_to(self)) in(self, STATE) = NOTHING;
    uint8_t *const what = goes_to(self, LOOKED_OVER), *const with = what ? part_in(what, WITH_ENTRANCES) : nullptr;
    const auto is_at = [self](Step step) { return in(self, STATE) == INSPECTS && in(self, STEP) == step; };
    const auto place = [&] { return in<Bits>(what, WHERE); };
    const auto goes = [&] {
        looks(self);
        ask(self, MOVES);
    };
    if (is_at(BEGINS)) {
        bool is_found = false;
        if (with && in<int32_t>(with, ENTRANCES) != -1) {
            for (void *one = of<void *>(0xbaf4d0, in<void *>(with, ENTRANCES)); one && !is_found; one = of<void *>(0xbaf570, one))
                if (void *const square = ask<void *>(one, SQUARE_OF, 0u)) {
                    float room[4];
                    is_found = tell<uint8_t>(0x7c9e60, self, tell<void *>(0x726930, square, room)) != 0;
                }
        } else {
            const Bits to = place();
            is_found = tell<uint8_t>(0x7c9e60, self, &to) != 0;
        }
        if (is_found) {
            in(self, STEP) = TURNS;
            goes();
        } else in(self, STATE) = NOTHING;
    }
    if (is_at(TURNS)) {
        looks(self);
        const float *const here = &in<const float>(self, WHERE), *const there = &in<const float>(what, WHERE);
        const float z = kept((Exact)there[2] - here[2]);
        const Exact y = (Exact)there[1] - here[1], x = (Exact)there[0] - here[0];
        const bool is_near = root((x * x + y * y) + (Exact)z * z) < NEAR_ENOUGH;
        const auto begins = [self] {
            in(self, STEP) = LOOKS;
            stands_still(self);
        };
        const uint32_t turned = tell(0x7c4970, self, time);
        bool is_there = is_near;
        if (turned == TURNED_AWAY) in(self, STATE) = NOTHING;
        else if (turned == TURNED_TO) {
            is_there = is_near || with;
            if (is_there) begins();
            else {
                in(self, STEP) = BEGINS;
                goes();
            }
        }
        if (is_there) {
            begins();
            in<float>(self, LOOKS_FOR) = LONG;
        }
    }
    if (is_at(LOOKS)) {
        const Bits to = place();
        tell(0x7c6280, self, &to, kept((Exact)time + time), 0u);
        const Exact left = (Exact)in<float>(self, LOOKS_FOR) - time;
        in<float>(self, LOOKS_FOR) = kept(left);
        if (left < 0) {
            const auto told = [&](bool is_said, uint32_t said, uint32_t otherwise) {
                if (is_said) {
                    says(self, said, what);
                    return;
                }
                const Referring its(0x40f6e0, what);
                tell(0x7a8f90, self, its.words, otherwise);
            };
            told(ask<Exact>(what, HOW_CLEAN) > 0.75f, SAYS_CLEAN, TOLD_DIRTY);
            told(ask<Exact>(what, HOW_WHOLE) < 0.2f, SAYS_BROKEN, TOLD_WHOLE);
            in(self, STATE) = NOTHING;
            of(0x7a6c70, self);
            goes();
        }
    }
    if (in(self, STATE) != NOTHING) return;
    in(self, WAITED) = 0;
    stands_still(self);
}

// what stands on a square and lets nobody through
struct Standing {
    uint32_t table, words[9];
    uint8_t rays[0x400];
    uint8_t is_met, unused[3];
    int32_t x, z;
    Standing(int32_t x, int32_t z, uint32_t first, uint32_t second, uint32_t least, uint32_t most) {
        enum : uint32_t { TABLE = 0xf2e99c, RAYS = 0x100 };
        const uint32_t kinds[] = {first, second}, how[] = {least, most};
        tell(0x488290, this, (uint32_t)RAYS, rays, how, kinds);
        table = TABLE;
        is_met = 0;
        this->x = x, this->z = z;
    }
    Standing(const Standing &) = delete;
    ~Standing() { of(0x4882d0, this); }
};
static_assert(sizeof(Standing) == 0x434 && offsetof(Standing, rays) == 0x28);

// ---- 0x492350 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __stdcall square_is_open(int32_t x, int32_t z) {   // not too steep, and nothing from one corner of it to the other
    g_repeats_zzzzzzd++;
    enum : uint32_t { LEFT = 0xc, FRONT = 0x10, WIDE = 0x14, DEEP = 0x18, LOOKER = 0x12f4634, PATHS = 0x133a270 };
    constexpr float STEEP = 2, INSIDE = 0.5f;
    uint8_t *const grid = grid_there();
    float low, high;
    tell(0x8bcf80, grid, x, z, &low, &high);
    if ((Exact)high - low > STEEP) return false;
    const auto edge = [grid](int32_t which, uint32_t size, uint32_t start) { return (Exact)which * in<float>(grid, size) + in<float>(grid, start); };
    const Place from = {kept(edge(x, WIDE, LEFT) + INSIDE), low, kept(edge(z, DEEP, FRONT) + INSIDE)};
    const Place to = {kept(edge(x + 1, WIDE, LEFT) - INSIDE), kept((Exact)high + STEEP), kept(edge(z + 1, DEEP, FRONT) - INSIDE)};
    const auto looks_for = [&](Standing &its) {
        if (!at(LOOKER)) {
            void *const made = made_new(0x24, 0x48a400);
            at<void *>(LOOKER) = made;
        }
        tell(0x48c5d0, at<void *>(LOOKER), &from, &to, &its);
    };
    Standing scenery(x, z, 8, 0, 0xc, 0), others(x, z, 0, 0, 0x1c00c, 0x4000004);
    looks_for(scenery);
    looks_for(others);
    if (scenery.is_met || others.is_met) return false;
    uint32_t unused[2];
    return !tell<uint8_t>(0x93da00, one_of(PATHS, 0x178, 0x947720), x, z, &unused[0], &unused[1]);
}

// ---- 0x67d550 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall curves_shown(uint8_t *self) {   // the colour that curves give, from each of their points to the next
    g_repeats_zzzzzzd++;
    enum : uint32_t { LEFT = 0x7c, TOP = 0x80, RIGHT = 0x84, BOTTOM = 0x88, RED = 0x104, GREEN = 0x108, BLUE = 0x10c, CLEAR = 0x110, HAS_CLEAR = 0x114, POINTS = 0, POINTS_MANY = 4, TIMES = 0x12f8230, WHITE = 0xffffffff };
    const auto curve = [self](uint32_t which) { return in<void *>(self, which); };
    const auto many = [&] { return in<int32_t>(curve(RED), POINTS_MANY); };
    if (curve(RED)) {
        const float wide = kept((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT)), high = kept((Exact)in<float>(self, BOTTOM) - in<float>(self, TOP));
        void *const painter = called<void *>(0x402f70);
        const int32_t parts = many() + 1;
        uint32_t *const bits = &at(TIMES);
        bits[0] = 0;
        for (int32_t i = 0; i < many(); i++) bits[i + 1] = in<const uint32_t *>(curve(RED), POINTS)[i];
        bits[many() + 1] = ONE;
        const float *const times = (const float *)bits;
        if (many() > 0) {
            const auto colour_at = [&](float time) {
                const auto value = [time](void *its) { return tell<Exact>(0x67cdd0, its, time); };
                const auto level = [](Exact its) { return (uint32_t)whole(its * 255.0f); };
                const float clear = self[HAS_CLEAR] ? kept(value(curve(CLEAR))) : 1;
                const uint32_t red = level(value(curve(RED)));
                uint32_t colour = level(clear) << 8 | red;
                colour = colour << 8 | level(value(curve(GREEN)));
                return colour << 8 | level(value(curve(BLUE)));
            };
            for (int32_t i = 0; i < parts; i++) {
                const uint32_t from = colour_at(times[i]), to = colour_at(times[i + 1]);
                const uint32_t corners[] = {from, to, from, to};
                const Rect where = {kept((Exact)wide * times[i]), 0, kept((Exact)wide * times[i + 1]), high};
                tell(0x694fb0, painter, &where, corners);
            }
        } else {
            const Rect where = {0, 0, wide, high};
            const uint32_t white = WHITE;
            tell(0x694e90, painter, &where, &white);
        }
    }
    of(0x6ace50, self);
}

// ---- 0x57b560 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall steps_drawn(uint8_t *self) {   // a short line ahead of each place where a rider steps, and one of its own
    g_repeats_zzzzzzd++;
    enum : uint32_t { ALL = 0x12f4e4c, FIRST = 0x64, CARS_MANY = 0x6b0, RIDERS_MANY = 0xc4, STEPS = 0x420, STEP_AT = 8, STEPS_MANY = 0xc, AHEAD = 8, PLACE_AT = 12, OWN_POSE = 0x120, WHITE = 0xffffffff, CYAN = 0xffff0000, YELLOW = 0xffffff00 };
    constexpr float LONG = 1.5f;
    const auto line = [](const float *pose, bool is_rounded, uint32_t from_colour, uint32_t to_colour) {
        const float *const ahead = pose + AHEAD, *const place = pose + PLACE_AT;
        const Exact up = (Exact)ahead[1] * LONG;
        const Place to = {kept((Exact)kept((Exact)ahead[0] * LONG) + place[0]), kept((is_rounded ? (Exact)kept(up) : up) + place[1]), kept((Exact)ahead[2] * LONG + place[2])};
        const Bits from = *(const Bits *)place;
        tell(0x481620, called<void *>(0x481560), &from, &to, from_colour, to_colour);
    };
    const Node *const node = in<const Node *>(at<void *>(ALL), FIRST);
    for (void *one = node && node->next ? node->value : nullptr; one; one = of<void *>(0x4bf970, one)) {
        uint8_t *const train = part_in(one, TRAIN);
        if (!train) continue;
        for (int32_t i = 0; i < in<int32_t>(train, CARS_MANY); i++) {
            void *const car = tell<void *>(0x5a7300, train, i);
            if (!car) continue;
            for (int32_t k = 0; k < in<int32_t>(car, RIDERS_MANY); k++) {
                void *const rider = tell<void *>(0x561240, car, k);
                if (!rider) continue;
                Text name;   // (not used)
                tell(0x510910, rider, &name.block);
                void *const steps = in<void *>(rider, STEPS);
                if (!steps) continue;
                for (int32_t n = 0; n < ask<int32_t>(steps, STEPS_MANY, 0u); n++) {
                    float pose[16];
                    ask(steps, STEP_AT, pose, (uint32_t)n);
                    line(pose, true, WHITE, CYAN);
                }
            }
        }
    }
    line(&in<const float>(self, OWN_POSE), false, YELLOW, YELLOW);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa19310[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb6, 0xa2, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::GullTakes", 0xa19310, first_0xa19310, (&gull_takes), &g_repeats_zzzzzzd);
static const uint8_t first_0xad6ac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZD::ColoursBarShown", 0xad6ac0, first_0xad6ac0, (&colours_bar_shown), &g_repeats_zzzzzzd);
static const uint8_t first_0xae1850[] = {0x83, 0xec, 0x5c, 0x53, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x60, 0x33, 0xdb, 0x3a, 0xc3};
REWRITE("RepeatsZZZZZZD::LinesSize", 0xae1850, first_0xae1850, (&lines_size), &g_repeats_zzzzzzd);
static const uint8_t first_0x484f60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x34, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZD::IconDrawn", 0x484f60, first_0x484f60, (&icon_drawn), &g_repeats_zzzzzzd);
static const uint8_t first_0xb42410[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0x14, 0x41, 0x00, 0x00, 0xe8, 0x50, 0xb3};
REWRITE("RepeatsZZZZZZD::ModelDrawn", 0xb42410, first_0xb42410, (&model_drawn), &g_repeats_zzzzzzd);
static const uint8_t first_0xa4b1a0[] = {0x6a, 0xff, 0x68, 0xcc, 0xfc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZD::CounterLaidOut", 0xa4b1a0, first_0xa4b1a0, (&counter_laid_out), &g_repeats_zzzzzzd);
static const uint8_t first_0x576270[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZZZD::MountGoesOn", 0x576270, first_0x576270, (&mount_goes_on), &g_repeats_zzzzzzd);
static const uint8_t first_0x76a450[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xeb, 0x0c, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::AnimalSeen", 0x76a450, first_0x76a450, (&animal_seen), &g_repeats_zzzzzzd);
static const uint8_t first_0x75b160[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe8, 0x03, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::EntranceGoesOn", 0x75b160, first_0x75b160, (&entrance_goes_on), &g_repeats_zzzzzzd);
static const uint8_t first_0x76b260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZD::ShowWatched", 0x76b260, first_0x76b260, (&show_watched), &g_repeats_zzzzzzd);
static const uint8_t first_0x762a10[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xbe, 0x08, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZZD::GuestMadeWhole", 0x762a10, first_0x762a10, (&guest_made_whole), &g_repeats_zzzzzzd);
static const uint8_t first_0x7de4d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZD::MendingEnds", 0x7de4d0, first_0x7de4d0, (&mending_ends), &g_repeats_zzzzzzd);
static const uint8_t first_0x769780[] = {0x6a, 0xff, 0x68, 0x58, 0x0c, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZD::GoodsBought", 0x769780, first_0x769780, (&goods_bought), &g_repeats_zzzzzzd);
static const uint8_t first_0xb2de20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x59, 0x28, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::NestLookedFor", 0xb2de20, first_0xb2de20, (&nest_looked_for), &g_repeats_zzzzzzd);
static const uint8_t first_0x68e3c0[] = {0x6a, 0xff, 0x68, 0x17, 0xb6, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZD::ChoicesShown", 0x68e3c0, first_0x68e3c0, (&choices_shown), &g_repeats_zzzzzzd);
static const uint8_t first_0x849f70[] = {0x6a, 0xff, 0x68, 0x1b, 0x10, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZD::SceneryCost", 0x849f70, first_0x849f70, (&scenery_cost), &g_repeats_zzzzzzd);
static const uint8_t first_0x798be0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x03, 0x4f, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::WateringGoesOn", 0x798be0, first_0x798be0, (&watering_goes_on), &g_repeats_zzzzzzd);
static const uint8_t first_0x79d920[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x5a, 0x56, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::LitterDropped", 0x79d920, first_0x79d920, (&litter_dropped), &g_repeats_zzzzzzd);
static const uint8_t first_0xa36c90[] = {0x6a, 0xff, 0x68, 0x1d, 0xd8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZD::IconPut", 0xa36c90, first_0xa36c90, (&icon_put), &g_repeats_zzzzzzd);
static const uint8_t first_0x7aa230[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x40, 0x66, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::InspectionGoesOn", 0x7aa230, first_0x7aa230, (&inspection_goes_on), &g_repeats_zzzzzzd);
static const uint8_t first_0x492350[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xae, 0xf0, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::SquareIsOpen", 0x492350, first_0x492350, (&square_is_open), &g_repeats_zzzzzzd);
static const uint8_t first_0x67d550[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x40, 0x53, 0x55, 0x56, 0x57, 0x8b};
REWRITE("RepeatsZZZZZZD::CurvesShown", 0x67d550, first_0x67d550, (&curves_shown), &g_repeats_zzzzzzd);
static const uint8_t first_0x57b560[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0b, 0xfe, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZD::StepsDrawn", 0x57b560, first_0x57b560, (&steps_drawn), &g_repeats_zzzzzzd);
