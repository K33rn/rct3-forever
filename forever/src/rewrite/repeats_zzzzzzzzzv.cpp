// Larger ones on their own: a film that plays, whether spots of light are hidden, pictures put on a new sheet, the land written out, the water of a
// kind counted and filled in, ground painted, a window drawn with those in it, fences put round a piece of track, a piece put where it belongs in a
// sorted list (tested by tools/equiv/tests/repeats_zzzzzzzzzv.inc).
#include "built_squares.h"
#include "card_buffers.h"
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "water_mesh.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzv;

template <class T> struct Listed { T *all; int32_t room, many; };

// ---- 0x476450 ----
// What a film is told to do is done, its sound is set, and what has happened to it is asked.
enum : int32_t { SILENT = -10000 };
int32_t decibels(float loud) {   // (in hundredths, as the system's sound takes them)
    if (loud <= 0.001f) return SILENT;
    if (loud >= 1.0f) return 0;
    Exact tens;
    __asm__("fldlg2; fxch %%st(1); fyl2x" : "=t"(tens) : "0"((Exact)loud));
    return whole(tens * 20.0f * 100.0f);
}
struct Film {
    struct Order { uint32_t what; union { uint32_t how; float seconds; }; };
    enum Orders : uint32_t { PLAY = 1, REWIND, PAUSE, GO_TO };
    enum State : uint32_t { PAUSED = 1, PLAYING, ENDED };
    const uint32_t *table;
    uint32_t unknown[6];
    float loud, side;
    uint32_t state, unknown_two[2];
    void *plays, *sounds, *places, *happens;   // (the system's own for a film)
    uint32_t unknown_three[2];
    uint8_t unknown_four, goes, unknown_five[6];
    uint8_t is_silent, unknown_six[0x23];
    uint8_t may;
    uint8_t unknown_seven[7];
    Listed<Order> orders;
    void tells(uint32_t slot) { ((void(__fastcall *)(Film *))table[slot / 4])(this); }
};
static_assert(__builtin_offsetof(Film, goes) == 0x49 && __builtin_offsetof(Film, is_silent) == 0x50 && __builtin_offsetof(Film, may) == 0x74 && __builtin_offsetof(Film, orders) == 0x7c);
template <class R = int32_t, class... A> R system_asked(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))(*(uint32_t **)object)[slot / 4])(object, a...); }
void __thiscall film_goes_on(Film *self, uint32_t) {
    g_repeats_zzzzzzzzzv++;
    enum Told : uint32_t { BEGUN = 8, IS_OVER = 0xc };
    enum System : uint32_t { RUN = 0x1c, HOLD = 0x20, PUT_PLACE = 0x38, PUT_LOUD = 0x1c, PUT_SIDE = 0x24, HAPPENED = 0x20, LET_GO = 0x30 };
    enum : uint32_t { AS_SAID = 1, TO_A_KEY = 4, MAY_SEEK = 1, TOLD_NOW = 1, LOUDNESS = 0x10eca08, WAS_COMPLETED = 1, LONGER = 0x475a30, MORE = 10 };
    const auto goes_to = [self](int64_t place, uint32_t how) { system_asked(self->places, PUT_PLACE, &place, how, (void *)nullptr, 0u); };
    for (int32_t i = 0; i < self->orders.many; i++) {
        const Film::Order order = self->orders.all[i];
        const auto at_once = [&] { return (self->orders.all[i].how & TOLD_NOW) != 0; };
        switch (order.what) {
        case Film::PLAY:
            if (!self->plays) break;
            system_asked(self->plays, RUN);
            if (at_once()) self->state = Film::PLAYING, self->goes = 1, self->tells(BEGUN);
            break;
        case Film::REWIND:
            if (self->places) goes_to(0, AS_SAID);
            break;
        case Film::PAUSE:
            if (!self->plays) break;
            system_asked(self->plays, HOLD);
            if (at_once()) self->state = Film::PAUSED, self->goes = 0;
            break;
        case Film::GO_TO:
            if (self->places && self->may & MAY_SEEK) {
                int64_t place;
                __asm__("fistpll %0" : "=m"(place) : "t"((Exact)order.seconds * 1e7f) : "st");
                goes_to(place, AS_SAID | TO_A_KEY);
            }
            break;
        }
    }
    if (self->sounds) {   // (to one side: the other side is made softer)
        const bool is_right = self->side > 0;
        const int32_t other = decibels(kept(is_right ? 1.0f - (Exact)self->side : (Exact)self->side + 1.0f));
        system_asked(self->sounds, PUT_SIDE, is_right ? -other : other);
        system_asked(self->sounds, PUT_LOUD, self->is_silent ? (int32_t)SILENT : decibels(kept((Exact)at<float>(LOUDNESS) * self->loud)));
    }
    self->orders.many = 0;
    for (;;) {
        uint32_t what, one, two;
        const bool is_any = system_asked(self->happens, HAPPENED, &what, &one, &two, 0u) >= 0;
        system_asked(self->happens, LET_GO, what, one, two);
        if (!is_any) break;
        if (what != WAS_COMPLETED) continue;
        Listed<Film::Order> &orders = self->orders;
        if (orders.room <= orders.many) tell(LONGER, &orders, orders.many + MORE);
        orders.all[orders.many].what = Film::PAUSE, orders.all[orders.many].how = TOLD_NOW;
        orders.many++;
        self->state = Film::ENDED;
        self->tells(IS_OVER);
    }
}

// ---- 0xc06630 ----
// How much of each of four spots can be seen is asked of the card: a square as large as the spot is drawn where it is, and the points that are not
// hidden are counted. The answers come later; the questions asked wait in a row until then.
struct Question {
    Question *next, *before;
    Question *its;
    void *asked;
    int32_t points;
    void out_of_row() { ((void(__fastcall *)(Question *))0xc06050)(this); }
    void ended() { tell(0xc064a0, this, 1u); }
    void into(Question **row) {
        Question *const first = (Question *)row;
        next = first->next, first->next->before = this, before = first, first->next = this;
    }
};
struct Spot {
    uint32_t unknown[2];
    float x, y, wide, high;
    uint32_t unknown_two;
    uint8_t is_on;
    uint8_t unknown_three[0x17];
    Question **waiting;
    uint32_t unknown_four;
    Question **unused;
    uint32_t unknown_five[3];
    Question **all;
    uint32_t unknown_six;
};
static_assert(sizeof(Spot) == 0x54 && __builtin_offsetof(Spot, is_on) == 0x1c && __builtin_offsetof(Spot, unused) == 0x3c && __builtin_offsetof(Spot, all) == 0x4c);
void __fastcall spots_asked(uint8_t *self) {
    g_repeats_zzzzzzzzzv++;
    enum At : uint32_t { CARD = 0x24c, IS_OFF = 0x4c1, IS_OFF_TOO = 0x4c3, WIDE_AT = 0x4d0, HIGH_AT = 0x4d4, FORM = 0x504, SPOTS = 0x514 };
    enum Told : uint32_t { BEGINS = 0x34, SHOWS = 0x44, ENDS = 0x50, LOOKS = 0xb0 };
    enum Card : uint32_t { NEW_QUESTION = 0x1d8, POINTS_SEEN = 9, ASK = 0x18, FROM_HERE = 2, TO_HERE = 1, LOOK = 0x13d0e34, FORMAT = 0x202 };
    enum : uint32_t { ANSWERED = 0xc06500, SHOWN = 0xbe8fe0, FAN = 4, CORNERS = 4, IN_ORDER = 0x40000000 };
    struct Corner { float x, y; uint32_t z, w, colour; };
    if (self[IS_OFF] || self[IS_OFF_TOO]) return;
    for (uint32_t i = 0; i < 4; i++) {
        Spot &spot = in<Spot[4]>(self, SPOTS)[i];
        if (!spot.is_on) continue;
        of<Exact>(ANSWERED, &spot);
        Question *question;
        if (*spot.unused) question = ((Question *)spot.unused)->its;
        else {
            void *asked;
            if (system_asked(in<void *>(self, CARD), NEW_QUESTION, (uint32_t)POINTS_SEEN, &asked)) continue;
            question = (Question *)memory(sizeof(Question));
            if (question) question->its = question, question->asked = asked, question->points = 1;
            question->into(spot.all);
        }
        if (system_asked(question->asked, ASK, (uint32_t)FROM_HERE)) {
            question->ended();
            continue;
        }
        void *const corners = card_vertices(CORNERS, FORMAT);
        if (Corner *const to = card_opened<Corner>(corners, CORNERS)) {
            const Exact wide = in<int32_t>(self, WIDE_AT) * (Exact)0.5f, high = in<int32_t>(self, HIGH_AT) * (Exact)0.5f;
            const Exact across = (Exact)spot.wide * 0.5f, along = (Exact)spot.high * 0.5f;
            const float left = kept((spot.x - across + 1.0f) * wide), right = kept((across + spot.x + 1.0f) * wide);
            const float top = kept((1.0f - (along + spot.y)) * high), bottom = kept((along - spot.y + 1.0f) * high);
            const int32_t points = whole((Exact)bottom - top) * whole((Exact)right - left);
            question->points = points > 1 ? points : 1;
            to[0] = {left, top, ONE, ONE, 0}, to[1] = {right, top, ONE, ONE, 0}, to[2] = {left, bottom, ONE, ONE, 0}, to[3] = {right, bottom, ONE, ONE, 0};
            card_closed(corners);
            ask(self, BEGINS);
            void *const shape = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHOWN)(FAN, corners, 0, IN_ORDER, 0, 0, 0, 0, 0, 0);
            ask(self, LOOKS, in(self, FORM), at(LOOK));
            ask(self, SHOWS, shape);
            if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
            ask(self, ENDS);
        }
        card_dropped(corners);
        if (system_asked(question->asked, ASK, (uint32_t)TO_HERE)) question->ended();
        else {
            question->out_of_row();
            question->into(spot.waiting);
        }
    }
}

// ---- 0xb9ac20 ----
// Whether what stands on a square may step over to the next one: that one is nobody's, both are open ground at the land's level, and the corners
// between are about as high. (The same two corners are compared whichever way it goes.)
uint8_t __thiscall may_step_over(uint8_t *self, int32_t column, int32_t row, uint32_t way) {
    g_repeats_zzzzzzzzzv++;
    enum At : uint32_t { MANY_ACROSS = 0x64, MANY_ALONG = 0x68, ALL = 0x6c, CORNERS = 0x24 };
    enum Way : uint32_t { TO_LEFT = 1, TO_BEHIND = 2, TO_RIGHT = 4, TO_BEFORE = 8 };
    enum : int32_t { NOBODYS = -1, OPEN = 2 };
    struct Owned { int32_t whose, kind, rest[4]; };
    struct Heights { float corner[4]; uint32_t rest[2]; };
    const int32_t across = in<int32_t>(self, MANY_ACROSS), along = in<int32_t>(self, MANY_ALONG);
    if (column < 1 || column > across - 2 || row < 1 || row > along - 2) return 0;   // (not on the edge)
    int32_t to_column = column, to_row = row;
    switch (way) {
    case TO_LEFT: to_column--; break;
    case TO_RIGHT: to_column++; break;
    case TO_BEFORE: to_row--; break;
    case TO_BEHIND: to_row++; break;
    default: return 0;
    }
    const auto owned = [&](int32_t x, int32_t z) -> const Owned & { return in<const Owned *>(self, ALL)[across * z + x]; };
    const Owned &from = owned(column, row);
    const int32_t whose = from.whose;
    if (whose < 0 || owned(to_column, to_row).whose >= 0 || from.kind != OPEN) return 0;
    if (!BuiltSquares::it()->filled_by(whose, column, row, 0) || !BuiltSquares::it()->filled_by(NOBODYS, to_column, to_row, 0)) return 0;
    uint8_t *const grid = grid_known();
    const auto corner = [grid](int32_t x, int32_t z, uint32_t which) -> Exact { return in<const Heights *>(grid, CORNERS)[(uint8_t)z * grid[ACROSS] + (uint8_t)x].corner[which]; };
    const auto is_apart = [&](uint32_t mine, uint32_t other) {
        const Exact by = corner(column, row, mine) - corner(to_column, to_row, other);
        return (by < 0 ? -by : by) > 0.1f;
    };
    return !is_apart(2, 3) && !is_apart(0, 1);
}

// ---- 0x7b7a80 ----
// The things of a list have their pictures on one sheet: another sheet is made in place of it, and each picture is put on that as it was.
struct Sized { uint32_t unknown; uint8_t across, along, unknown_two[6]; float left, front, wide, deep; };
struct Shape { uint32_t place[3], unknown; uint32_t size[3], unknown_two; };
static_assert(sizeof(Shape) == 0x20 && __builtin_offsetof(Sized, left) == 0xc);
void __thiscall pictures_put_anew(uint8_t *self, const Sized *given) {
    g_repeats_zzzzzzzzzv++;
    enum At : uint32_t { THINGS = 0x1c, SHEET = 0x4c, IS_AT = 0x18c };
    enum : uint32_t { POINT_MADE = 0x407490, PAGE_ENDED = 0x7b2ab0, SHEET_MADE = 0x7b3e60, PUT = 0x7b53a0, MADE_EACH = 0x402b90, ENDED_EACH = 0xddcf39, POINT = 0x10, PAGE_SIZE = 0x1c, DEEP_IN = 6 };
    struct Page { uint32_t unknown[6]; const uint32_t (*shapes)[8]; };
    struct Sheet { uint32_t unknown[2]; Page *pages; uint32_t unknown_two[4]; };
    static_assert(sizeof(Page) == PAGE_SIZE && sizeof(Sheet) == 0x1c);
    Between<uint8_t> &things = in<Between<uint8_t>>(self, THINGS);
    Sheet *&sheet = in<Sheet *>(self, SHEET);
    const int32_t many = things.until - things.from;
    Shape *were = nullptr;
    if (many && sheet) {
        were = (Shape *)room_for_many(many * sizeof(Shape));
        if (were) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))MADE_EACH)(were, POINT, many * 2, POINT_MADE);
        Shape *to = were;
        things.each([&](uint8_t **thing) {
            const uint32_t where = in(*thing, IS_AT);
            const uint32_t *const its = sheet->pages[where >> 16].shapes[where & 0xffff];
            for (uint32_t k = 0; k < 3; k++) to->place[k] = its[k], to->size[k] = its[3 + k];
            to++;
            return true;
        });
    }
    if (Sheet *const old = sheet) {
        if (old->pages) {   // (how many there are is kept before them)
            uint32_t *const counted = (uint32_t *)old->pages - 1;
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))ENDED_EACH)(old->pages, PAGE_SIZE, *counted, PAGE_ENDED);
            freed(counted);
        }
        destroyed(old);
    }
    sheet = nullptr;
    if (given) {
        const float wide = kept((Exact)given->across * given->wide), deep = kept((Exact)given->along * given->deep);
        if (void *const room = memory(sizeof(Sheet))) {
            const float end[2] = {kept((Exact)wide + given->left), kept((Exact)deep + given->front)};
            sheet = tell<Sheet *>(SHEET_MADE, room, (uint32_t)DEEP_IN, &given->left, end);
        }
        const uint32_t nowhere[3] = {0, 0, 0};
        const Shape *from = were;
        things.each([&](uint8_t **thing) {
            const uint32_t *const place = from ? from->place : nowhere, *const size = from ? from->size : nowhere;
            const uint32_t where = tell(PUT, sheet, thing, place, size);
            in(*thing, IS_AT) = where;
            if (from) from++;
            return true;
        });
    }
    freed(were);
}

// ---- 0x8d3ce0 ----
// The land written out: how large it is, then each square's heights, grounds and sides. What is written is also summed up, scrambled, so that the
// reader can tell whether it is whole.
struct Writing {
    uint32_t unknown[4];
    uint32_t sum;
    uint16_t scrambles;
    enum : uint32_t { WRITTEN = 0xbe4060 };
    void put(const void *from, uint32_t size) {
        enum : uint16_t { TIMES = 0x3193, LESS = 0x58bf };
        tell(WRITTEN, this, from, size);
        for (uint32_t i = 0; i < size; i++) {
            const uint8_t scrambled = scrambles >> 8 ^ ((const uint8_t *)from)[i];
            scrambles = (uint16_t)(LESS - (scrambled + scrambles) * TIMES);
            sum += scrambled;
        }
    }
    template <class T> void put(const T &value) { put(&value, sizeof value); }
};
static_assert(__builtin_offsetof(Writing, scrambles) == 0x14);
void __thiscall land_written(uint8_t *self, uint32_t which, Writing *to) {
    g_repeats_zzzzzzzzzv++;
    enum At : uint32_t { GRIDS = 0x28, SQUARES = 0x24 };
    struct Square { uint32_t height[4]; uint8_t ground, under, sides, sides_too, rest[4]; };
    struct Written { uint32_t height[4]; uint8_t ground, under, none[2], sides, all, rest[2]; };
    enum : uint32_t { MORE = 0x12 };
    static_assert(sizeof(Square) == 0x18 && sizeof(Written) == 0x18);
    uint8_t *const grid = in<uint8_t *>(in<uint8_t *>(self, GRIDS) + which, 0);
    const uint8_t across = grid[ACROSS], along = grid[ALONG];
    to->put((uint32_t)(across * along * sizeof(Written) + MORE));
    to->put(across);
    to->put(along);
    for (uint32_t side = LEFT; side <= DEEP; side += 4) to->put(in(grid, side));
    for (uint32_t row = 0; row < along; row++)
        for (uint32_t column = 0; column < across; column++) {
            const Square &its = in<const Square *>(grid, SQUARES)[grid[ACROSS] * row + column];
            Written out = {{its.height[0], its.height[1], its.height[2], its.height[3]}, its.ground, its.under, {0, 0}, its.sides, 0xff, {0, 0}};
            to->put(out);
        }
}

// ---- 0x95b320 ----
// Where the water's mesh meets the edge of the land below a level: each such square of the edge, going round it.
struct EdgeSquare { int32_t column, row; uint16_t side, kind; float level; };
int32_t __thiscall edges_at_level(Mesh *self, float level, EdgeSquare *to) {
    g_repeats_zzzzzzzzzv++;
    enum : uint32_t { EDGE_OF = 0x95a570, IS_WET = 0x20 };
    enum Side : uint16_t { LEFT_SIDE, BACK_SIDE, RIGHT_SIDE, FRONT_SIDE };
    uint8_t *const grid = grid_known();
    const int32_t across = grid[ACROSS], along = grid[ALONG];
    int32_t corner = 0, many = 0;
    const auto next = [&](int32_t column, int32_t row, uint16_t side) {
        const uint16_t edge = tell<uint16_t>(EDGE_OF, self, corner, corner + 1);
        corner += 2;
        const Triangle &its = self->triangles[self->edges[edge].left];
        if (!(its.under & IS_WET)) return;
        const auto is_below = [&](uint32_t which) { return self->places[its.corner[which]][1] < level; };
        if (is_below(0) || is_below(1)) to[many++] = {column, row, side, its.kind, level};
    };
    for (int32_t column = 0; column < across; column++) next(column, 0, RIGHT_SIDE);
    for (int32_t row = 0; row < along; row++) next(across - 1, row, BACK_SIDE);
    for (int32_t column = across - 1; column >= 0; column--) next(column, along - 1, FRONT_SIDE);
    for (int32_t row = along - 1; row >= 0; row--) next(0, row, LEFT_SIDE);
    return many;
}

// ---- 0x8e5170 ----
// The ground painted within a circle: on the squares whose corners are in it or that hold its middle, all of them or every other one.
void __fastcall ground_painted(uint8_t *self) {
    g_repeats_zzzzzzzzzv++;
    enum At : uint32_t { X = 0x130, Z = 0x138, HOW_FAR = 0x140, IS_UNDER = 0x144, GROUND = 0x148, SQUARES = 0x24 };
    enum : uint32_t { KEYS = 0x440fd0, IS_DOWN = 0x43ffb0, ONTO_ALL = 0x28, SQUARE_AT = 0x8bcc90, CORNERS_OF = 0x2c, CHANGED = 0xc, PATTERN = 0x1313c94, EDGE_CHANGED = 0x8d3500, MAP_OF = 0x1103be0, MAP_CHANGED = 0x42db10 };
    enum : uint32_t { IS_LAND = 2, TOP_CHANGED = 4, UNDER_CHANGED = 8 };
    enum Pattern : uint32_t { EVERY_ONE, EVERY_OTHER, THE_OTHERS };
    struct Square { float height[4]; uint8_t top, under, flags, more, rest[4]; };
    struct { Place at; uint32_t none; } corner[4];
    uint8_t *const grid = grid_known();
    const bool onto_all = tell<uint8_t>(IS_DOWN, called<void *>(KEYS), (uint32_t)ONTO_ALL);
    const float *const &reach = in<const float *>(self, HOW_FAR);
    const float &x = in<float>(self, X), &z = in<float>(self, Z);
    uint8_t first_column, first_row, last_column, last_row;
    tell(SQUARE_AT, grid, kept((Exact)x - *reach), kept((Exact)z - *reach), &first_column, &first_row);
    tell(SQUARE_AT, grid, kept((Exact)*reach + x), kept((Exact)*reach + z), &last_column, &last_row);
    const float far_squared = kept((Exact)*reach * *reach);
    for (uint32_t row = first_row; row <= last_row; row++)
        for (uint32_t column = first_column; column <= last_column; column++) {
            for (auto &its : corner) its.none = NO_NUMBER;
            ask(grid, CORNERS_OF, corner, column, row);
            bool is_in = x >= corner[0].at.x && x <= corner[1].at.x && z >= corner[0].at.z && z <= corner[2].at.z;
            for (uint32_t k = 0; k < 4 && !is_in; k++) {
                const Exact across = (Exact)x - corner[k].at.x, along = (Exact)z - corner[k].at.z;
                is_in = along * along + across * across <= far_squared;
            }
            const auto square = [&]() -> Square & { return in<Square *>(grid, SQUARES)[grid[ACROSS] * row + column]; };
            if (is_in && !onto_all && !(square().flags & IS_LAND)) is_in = false;
            const uint32_t pattern = at(PATTERN);
            const bool is_odd = (column + row) & 1;
            if ((pattern == EVERY_OTHER && is_odd) || (pattern == THE_OTHERS && !is_odd) || !is_in) continue;
            (self[IS_UNDER] ? square().under : square().top) = self[GROUND];
        }
    // (and what is next to it is drawn anew)
    const int32_t to_row = last_row < grid[ALONG] - 1 ? last_row + 1 : last_row, to_column = last_column < grid[ACROSS] - 1 ? last_column + 1 : last_column;
    const int32_t from_row = first_row ? first_row - 1 : 0, from_column = first_column ? first_column - 1 : 0;
    ask(grid, CHANGED, from_column, from_row, to_column, to_row, (uint32_t)(self[IS_UNDER] ? UNDER_CHANGED : TOP_CHANGED));
    if (!first_column || !first_row || last_column == grid[ACROSS] - 1 || last_row == grid[ALONG] - 1) of(EDGE_CHANGED, called<void *>(0x40a090));
    tell(MAP_CHANGED, at<void *>(MAP_OF), (uint32_t)first_column, (uint32_t)first_row, (uint32_t)last_column, (uint32_t)last_row);
}

// ---- 0x6afe60 ----
// A window drawn: what lies behind it, itself and those in it, and those before it, each list from its end. What is not reached while a lesson goes
// on is darkened.
struct Window {
    enum At : uint32_t { AROUND = 0x5c, WITHIN = 0x74, INNER = 0x8c, FLAGS = 0x94, LOOKS = 0xc8 };
    enum Told : uint32_t { KIND = 0x2c, DRAWN = 0x34, FRAMED = 0x38, IS_REACHED = 0xb4 };
    enum Bit : uint32_t { IS_SHOWN = 1 << 0, IS_IDLE = 1 << 3, IS_POINTED_AT = 1 << 5, IS_DRAWN_APART = 1 << 14, IS_QUIET = 1 << 20, IS_NEVER_DARK = 1 << 21 };
};
void __fastcall window_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzv++;
    enum : uint32_t { WRITER_OF = 0x402f70, LESSON = 0x1342708, LESSON_IS_ON = 0xa4, SCALES = 0xa1f810, SCALE_OF = 0xa1d240, AREA_BEGUN = 0x6948f0, AREA_ENDED = 0x694c10, DARKENED = 0x6ae890 };
    enum : uint32_t { MARKS = 0x1103c74, COLOUR_OF = 0x402c40, BOXED = 0x694e90, IS_ACTIVE = 0x12f84a4, IS_LAST = 1 };
    const auto flags = [self] { return in(self, Window::FLAGS); };
    if (!(flags() & Window::IS_SHOWN)) return;
    void *const writer = called<void *>(WRITER_OF);
    void *const lesson = at<void *>(LESSON), *const scales = lesson ? of<void *>(SCALES, lesson) : nullptr;
    const float times = scales ? kept(tell<Exact>(SCALE_OF, scales, self)) : 1.0f;
    const Rect &its = in<Rect>(self, X0);
    const auto begun = [writer](const void *area, const void *from, const void *scale, uint32_t how) { return tell<uint8_t>(AREA_BEGUN, writer, area, from, scale, how, 0u, -1.0f) != 0; };
    const auto list_drawn = [self](uint32_t list) {
        for (const Row *row = in<const Row *>(self, list); row && row->before; row = row->before)
            if (row->its && !(in(row->its, Window::FLAGS) & Window::IS_DRAWN_APART)) window_drawn((uint8_t *)row->its);
    };
    const Exact left_out = (1.0f - (Exact)times) * 0.5f, across = left_out * wide(self), along = high(self) * left_out;   // (kept in the middle when it is made smaller)
    const float from[2] = {kept((Exact)kept(across) + its.left), kept(along + its.top)}, scale[2] = {times, times};
    if (!begun(&its, from, scale, in(self, Window::LOOKS))) return;
    const Rect all = {0, 0, kept(wide(self)), kept(high(self))};
    if (begun(&all, self + Window::INNER, nullptr, 0)) {
        uint8_t *const *const goes_on = at<uint8_t *const *>(LESSON);
        const bool is_lesson = goes_on && *goes_on && (*goes_on)[LESSON_IS_ON];
        const bool is_reached = !ask<uint8_t>(self, Window::IS_REACHED) && !(flags() & Window::IS_IDLE) && !(flags() & Window::IS_NEVER_DARK);
        const auto darkened = [self](uint32_t how) { tell(DARKENED, self, how); };
        if (is_lesson && !is_reached) darkened(0);
        ask(self, Window::DRAWN);
        if (at(MARKS) && flags() & Window::IS_POINTED_AT) {
            uint32_t colour;
            const void *const made = tell<const void *>(COLOUR_OF, &colour, 0.0f, 0.2f, 0.2f, 0.2f);
            const Rect box = {0, 0, kept(wide(self)), kept(high(self))};
            tell(BOXED, writer, &box, made);
        }
        if (flags() & Window::IS_POINTED_AT) {
            if (self == at<uint8_t *>(PAGE)) at<uint8_t>(IS_ACTIVE) = 0;
            else if (!(flags() & (Window::IS_IDLE | Window::IS_QUIET))) at<uint8_t>(IS_ACTIVE) = 1;
        }
        if (is_lesson && ask(self, Window::KIND) != IS_LAST && is_reached) darkened(1);
        list_drawn(Window::WITHIN);
        if (is_lesson && ask(self, Window::KIND) == IS_LAST && is_reached) darkened(1);
        of(AREA_ENDED, writer);
    }
    list_drawn(Window::AROUND);
    ask(self, Window::FRAMED);
    of(AREA_ENDED, writer);
}

// ---- 0x52ee80 ----
// Fences put round a piece of track: along each side that has none of the piece's own beside it, but not across where the track goes on.
struct PieceKind {
    struct Tile { uint8_t flags, unknown[3]; int32_t height; uint32_t rest[3]; };
    enum : uint32_t { HAS_LOW_ONES = 1 << 21 };
    enum : uint8_t { IS_THERE = 1 };
    uint32_t unknown, flags, unknown_two[2];
    int32_t across, along;
    const Tile *tiles;
    bool is_low(int32_t column, int32_t row) const {
        const Tile &its = tiles[across * row + column];
        return its.flags & IS_THERE && (Exact)its.height < 0.01f;
    }
};
struct Piece { const PieceKind *kind; uint32_t unknown[2]; int32_t height; uint32_t turn; };
void __thiscall fences_around(Listed<void *> *self, Piece *piece, uint32_t fence, uint32_t look, uint32_t is_wanted, int32_t from_column, int32_t from_row, int32_t to_column, int32_t to_row) {
    g_repeats_zzzzzzzzzv++;
    enum : uint32_t { ENDED_ALL = 0x52edd0, SQUARE_OF = 0x828560, MADE = 0x42eb40, WANTED = 0x42e720, LONGER = 0x417c20, MORE = 0x20 };
    enum Side : uint32_t { TO_LEFT = 1, TO_BEHIND = 2, TO_RIGHT = 4, TO_BEFORE = 8 };
    if (self->many) of(ENDED_ALL, self);
    for (int32_t row = 0; row < piece->kind->along; row++)
        for (int32_t column = 0; column < piece->kind->across; column++) {
            const PieceKind &kind = *piece->kind;
            // (a piece of one square's breadth has only its first edge here)
            const bool is_top = row == 0, is_bottom = row && row == kind.along - 1, is_first = column == 0, is_last = column && column == kind.across - 1;
            uint32_t sides = 0;
            if (kind.flags & PieceKind::HAS_LOW_ONES) {
                if (!kind.is_low(column, row)) continue;
                if (is_first || !kind.is_low(column - 1, row)) sides |= TO_LEFT;
                if (is_last || !kind.is_low(column + 1, row)) sides |= TO_RIGHT;
                if (is_top || !kind.is_low(column, row - 1)) sides |= TO_BEFORE;
                if (is_bottom || !kind.is_low(column, row + 1)) sides |= TO_BEHIND;
            } else sides = (is_first ? TO_LEFT : is_last ? TO_RIGHT : 0u) | (is_top ? TO_BEFORE : is_bottom ? TO_BEHIND : 0u);
            if (!sides) continue;
            int32_t x, z;
            tell(SQUARE_OF, piece, column, row, &x, &z);
            for (uint32_t k = 0; k < 4; k++) {
                if (!(sides & 1u << k)) continue;
                static constexpr int8_t TO[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
                const uint32_t way = (piece->turn + k) & 3;
                const int32_t next_x = x + TO[way][0], next_z = z + TO[way][1];
                if ((next_x == from_column && next_z == from_row) || (next_x == to_column && next_z == to_row)) continue;
                const int32_t height = piece->height;
                if (self->many >= self->room) tell(LONGER, self, self->many + MORE);
                void **const slot = &self->all[self->many];
                *slot = ((void *(__fastcall *)(int32_t, int32_t, float, uint32_t, uint32_t, uint32_t, uint32_t))MADE)(x, z, kept(height), way, fence, look, 0);
                if (is_wanted) of(WANTED, self->all[self->many]);
                self->many++;
            }
        }
}

// ---- 0x891a20 ----
// A piece put where it belongs among those kept in order, and its group among the groups: a group knows where its last one ends.
struct Kept {   // (one of those in order)
    uint8_t flags, unknown[3];
    uint32_t number, unknown_two, group;
    uint32_t rest[0x50];
};
static_assert(sizeof(Kept) == 0x150);
struct Group {
    uint32_t its;
    uint8_t is_apart, unknown[3];
    int32_t until;
};
struct InOrder {
    uint32_t unknown[4];
    uint8_t *places;   // (of each one by its number)
    Kept *all;
    int32_t many, room, plain_many;
    uint32_t unknown_two[3];
    float least[3];
    uint32_t unknown_three;
    float most[3];
    uint32_t unknown_four;
    Group *groups;
    int32_t groups_many, groups_room, plain_groups;
};
static_assert(__builtin_offsetof(InOrder, least) == 0x30 && __builtin_offsetof(InOrder, groups) == 0x50);
void __thiscall piece_inserted(InOrder *self, const Kept *piece, const Place *least, const Place *most) {
    g_repeats_zzzzzzzzzv++;
    enum : uint32_t { PLACE_OF = 0x88f9a0, GROUP_OF = 0x88fa10, COPIED = 0x88d160, BLANK = 0x88d140, MADE_EACH = 0x402b90, PLACES = 0x3b4, MORE = 0x20, MORE_GROUPS = 0x10 };
    enum : uint8_t { IS_APART = 1 };
    const auto copied = [](Kept *to, const Kept *from) { tell(COPIED, to, from); };
    const auto place = [self](uint32_t number) -> int32_t & { return in<int32_t *>(self->places, PLACES)[number]; };
    const int32_t at_place = tell<int32_t>(PLACE_OF, self, piece->group, (uint32_t)(piece->flags & IS_APART));
    const auto moved_up = [&](int32_t i, const Kept *from) {
        copied(&self->all[i], from);
        place(self->all[i].number) = i;
    };
    if (self->many >= self->room) {
        Kept *const old = self->all;
        const int32_t room = self->many + MORE;
        Kept *const all = (Kept *)room_for_many(room * sizeof(Kept));
        if (all) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))MADE_EACH)(all, sizeof(Kept), room, BLANK);
        self->all = all;
        for (int32_t i = 0; i < at_place; i++) copied(&self->all[i], &old[i]);
        for (int32_t i = at_place + 1; i <= self->many; i++) moved_up(i, &old[i - 1]);
        freed(old);
        self->room = room;
    } else
        for (int32_t i = self->many; i > at_place; i--) moved_up(i, &self->all[i - 1]);
    self->many++;
    for (uint32_t k = 0; k < 3; k++)
        if ((&least->x)[k] < self->least[k]) in(&self->least[k], 0) = in((void *)least, k * 4);
    for (uint32_t k = 0; k < 3; k++)
        if ((&most->x)[k] > self->most[k]) in(&self->most[k], 0) = in((void *)most, k * 4);
    place(piece->number) = at_place;
    Kept *const its = &self->all[at_place];
    copied(its, piece);
    if (!(its->flags & IS_APART)) self->plain_many++;

    int32_t group;
    if (tell<uint8_t>(GROUP_OF, self, piece->group, (uint32_t)(piece->flags & IS_APART), &group)) {
        for (int32_t i = group; i < self->groups_many; i++) self->groups[i].until++;
        return;
    }
    const auto later = [self](int32_t i, const Group &from) {
        self->groups[i] = from;
        self->groups[i].until++;
    };
    if (self->groups_many >= self->groups_room) {
        Group *const old = self->groups;
        const int32_t room = self->groups_many + MORE_GROUPS;
        self->groups = (Group *)room_for_many(room * sizeof(Group));
        for (int32_t i = 0; i < group; i++) self->groups[i] = old[i];
        for (int32_t i = group + 1; i <= self->groups_many; i++) later(i, old[i - 1]);
        freed(old);
        self->groups_room = room;
    } else
        for (int32_t i = self->groups_many; i > group; i--) later(i, self->groups[i - 1]);
    Group &new_one = self->groups[group];
    new_one.its = piece->group, new_one.is_apart = piece->flags & IS_APART, new_one.until = at_place + 1;
    self->groups_many++;
    if (!(its->flags & IS_APART)) self->plain_groups++;
}

// The water of one kind, as halves of the land's squares: which corners of a half are wet, and the squares beside it that the water may come down to.
struct HalfSquare {
    uint8_t column, row, is_second, unknown;
    uint32_t unknown_two[4];
    uint32_t wet;   // (a bit for each corner of the half)
};
static_assert(__builtin_offsetof(HalfSquare, wet) == 0x14);
struct WaterSquares {
    Between<HalfSquare> halves;
    uint32_t unknown_three[4];
    float level;
};
static_assert(__builtin_offsetof(WaterSquares, level) == 0x30);
struct LandSquare { float corner[4]; uint8_t ground[3], meets, rest[4]; };
struct Beside {   // (where a half meets the next square: its own two corners and the other's)
    uint8_t wet, next_row, next_column, is_same, mine[2], others[2];
};
constexpr Beside BESIDE[2][2] = {{{3, 1, 0, 4, {1, 0}, {3, 2}}, {5, 0, 1, 1, {0, 2}, {1, 3}}}, {{3, 1, 0, 8, {2, 3}, {0, 1}}, {5, 0, 1, 2, {3, 1}, {2, 0}}}};
template <class F> void each_beside(uint8_t *grid, const HalfSquare &half, F does) {   // (those whose corners are not the same as the square's)
    enum : uint32_t { SQUARES = 0x24 };
    const int32_t by = half.is_second ? 1 : -1;
    const LandSquare *const squares = in<const LandSquare *>(grid, SQUARES);
    for (const Beside &side : BESIDE[half.is_second ? 1 : 0]) {
        if (!(half.wet & side.wet)) continue;
        if (!half.is_second ? !(side.next_row ? half.row : half.column) : side.next_row ? half.row >= (uint8_t)(grid[ALONG] - 1) : half.column >= (uint8_t)(grid[ACROSS] - 1)) continue;
        const LandSquare &its = squares[half.row * grid[ACROSS] + half.column];
        if (its.meets & side.is_same) continue;
        does(side, its, squares[(uint8_t)(half.row + by * side.next_row) * grid[ACROSS] + (uint8_t)(half.column + by * side.next_column)]);
    }
}

// ---- 0x90fbb0 ----
void __thiscall water_filled(WaterSquares *self, void **corners, void **numbers, uint32_t *many, float *low, float *all_levels) {
    g_repeats_zzzzzzzzzv++;
    enum : uint32_t { CORNERS_OF = 0x2c, SIDE_FILLED = 0x95ec30 };
    struct { Place at; uint32_t none; } place[4];
    for (auto &its : place) its.none = NO_NUMBER;
    uint8_t *const grid = grid_known();
    *low = 1e9f, *all_levels = 0;
    self->halves.each([&](HalfSquare **at) {
        const HalfSquare &half = **at;
        ask(grid, CORNERS_OF, place, (uint32_t)half.column, (uint32_t)half.row);
        static constexpr uint8_t HALVES[2][3] = {{0, 2, 1}, {3, 1, 2}}, FIRST_WET[] = {0, 0, 2, 2, 1, 0, 1, 0};   // (the corners of each half, and where its wet ones begin)
        if (half.wet - 1 < 7) {
            const auto corner = [&](uint32_t which) -> const float * { return &place[HALVES[half.is_second ? 1 : 0][(FIRST_WET[half.wet] + which) % 3]].at.x; };
            const uint32_t how = half.wet == 7 ? WHOLE_WET : half.wet & (half.wet - 1) ? TWO_WET : ONE_WET;
            wet_filled(how, corners, numbers, many, self->level, corner(0), corner(1), corner(2), all_levels, low);
        }
        each_beside(grid, half, [&](const Beside &side, const LandSquare &, const LandSquare &next) {
            ((void(__fastcall *)(void **, void **, uint32_t *, float, const void *, const void *, float, float, float *, float *))SIDE_FILLED)(corners, numbers, many, self->level, &place[side.mine[0]], &place[side.mine[1]],
                                                                                                                                       next.corner[side.others[0]], next.corner[side.others[1]], all_levels, low);
        });
        return true;
    });
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x476450[] = {0x83, 0xec, 0x24, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x84, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZV::FilmGoesOn", 0x476450, first_0x476450, (&film_goes_on), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0xc06630[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x30, 0x53, 0x55, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZV::SpotsAsked", 0xc06630, first_0xc06630, (&spots_asked), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0xb9ac20[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x14, 0x83, 0xf9, 0x01};
REWRITE("RepeatsZZZZZZZZZV::MayStepOver", 0xb9ac20, first_0xb9ac20, (&may_step_over), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x7b7a80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x16, 0x70, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZV::PicturesPutAnew", 0x7b7a80, first_0x7b7a80, (&pictures_put_anew), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x8d3ce0[] = {0x83, 0xec, 0x30, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x89, 0x44, 0x24, 0x2c, 0x8b, 0x41};
REWRITE("RepeatsZZZZZZZZZV::LandWritten", 0x8d3ce0, first_0x8d3ce0, (&land_written), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x95b320[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x33, 0xed, 0x57, 0x8b, 0xf1, 0x89, 0x6c, 0x24};
REWRITE("RepeatsZZZZZZZZZV::EdgesAtLevel", 0x95b320, first_0x95b320, (&edges_at_level), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x8e5170[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZV::GroundPainted", 0x8e5170, first_0x8e5170, (&ground_painted), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x6afe60[] = {0x83, 0xec, 0x24, 0x57, 0x8b, 0xf9, 0xf6, 0x87, 0x94, 0x00, 0x00, 0x00, 0x01, 0x0f};
REWRITE("RepeatsZZZZZZZZZV::WindowDrawn", 0x6afe60, first_0x6afe60, (&window_drawn), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x52ee80[] = {0x83, 0xec, 0x24, 0x8b, 0x41, 0x08, 0x85, 0xc0, 0x89, 0x4c, 0x24, 0x04, 0x74, 0x05};
REWRITE("RepeatsZZZZZZZZZV::FencesAround", 0x52ee80, first_0x52ee80, (&fences_around), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x891a20[] = {0x6a, 0xff, 0x68, 0xeb, 0x4f, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZV::PieceInserted", 0x891a20, first_0x891a20, (&piece_inserted), &g_repeats_zzzzzzzzzv);
static const uint8_t first_0x90fbb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x57};
REWRITE("RepeatsZZZZZZZZZV::WaterFilled", 0x90fbb0, first_0x90fbb0, (&water_filled), &g_repeats_zzzzzzzzzv);
