// Pairs of functions that do the same for two kinds of things, the first lot found by likeness (tested by tools/equiv/tests/repeats_zzzzzzzzzg.inc).
#include "libraries.h"
#include "ray_meets.h"
#include "sound_begun.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzg;
void *room_shared(void *pools, uint32_t take, int32_t which) { return tell<void *>(take, pools, which); }

// ---- rows kept in rooms of 1, 2, 4... from a pool: one more, one fewer ----
struct Rows {
    void *pools;
    int32_t smallest;
    uint32_t *all;
    int32_t room;   // (as a power of two; -1: none)
    int32_t count;
    bool is_full() const { return count >= (room < 0 ? 0 : 1 << room); }
};
template <uint32_t WORDS, uint32_t TAKE, uint32_t GIVE> struct RowsOf : Rows {
    void given_back(int32_t which, uint32_t *rows) { tell(GIVE, pools, which, rows); }
    void moved(int32_t to, int32_t many) {   // (the rows with it)
        uint32_t *const before = all;
        all = (uint32_t *)room_shared(pools, TAKE, to);
        if (room >= 0) {
            for (int32_t i = 0; i < many; i++)
                for (uint32_t k = 0; k < WORDS; k++) all[i * WORDS + k] = before[i * WORDS + k];
            given_back(room, before);
        }
        room = to;
    }
    void emptied(int32_t to) {
        if (room >= 0) given_back(room, all);
        room = to;
        all = (uint32_t *)room_shared(pools, TAKE, to);
    }
};
template <uint32_t WORDS, uint32_t TAKE, uint32_t GIVE> void __fastcall one_row_more(RowsOf<WORDS, TAKE, GIVE> *self, uint32_t, uint8_t is_filled_anew) {
    g_repeats_zzzzzzzzzg++;
    if (self->is_full()) {
        const int32_t next = self->room + 1 < self->smallest ? self->smallest : self->room + 1;
        if (is_filled_anew) self->emptied(next);
        else self->moved(next, self->count);
    }
    self->count++;
}
template <uint32_t WORDS, uint32_t TAKE, uint32_t GIVE> void __fastcall one_row_fewer(RowsOf<WORDS, TAKE, GIVE> *self, uint32_t, uint8_t is_filled_anew) {
    g_repeats_zzzzzzzzzg++;
    const int32_t smaller = self->room - 1, left = self->count - 1;
    if (left <= 0) {
        if (self->room >= 0) self->given_back(self->room, self->all), self->all = nullptr, self->room = -1;
    } else if (left <= (smaller < 0 ? 0 : 1 << smaller) && smaller >= self->smallest) {
        if (is_filled_anew) self->emptied(smaller);
        else self->moved(smaller, left);
    }
    self->count--;
}

// ---- 0x58a8b0 ----
// What a turned body is hit at, out of its own sums into the park's.
struct TurnedBody {
    uint32_t unknown;
    void *its;
    uint32_t unknown_two[2];
    float rows[4][4];
};
static_assert(__builtin_offsetof(TurnedBody, rows) == 0x10);
void hit_in_park(const TurnedBody &self, Place &where, Place &facing) {
    const auto &m = self.rows;
    const auto moved = [&](uint32_t k) { return ((Exact)m[0][k] * where.x + (Exact)m[2][k] * where.z) + (Exact)m[1][k] * where.y + m[3][k]; };
    const float z = kept(moved(2));
    const Exact x = ((Exact)m[2][0] * where.z + (Exact)m[1][0] * where.y) + (Exact)m[0][0] * where.x + m[3][0], y = moved(1);
    where = {kept(x), kept(y), z};
    Place by_z, by_y;
    by_z = {kept((Exact)m[2][0] * facing.z), kept((Exact)m[2][1] * facing.z), kept((Exact)m[2][2] * facing.z)};
    by_y = {kept((Exact)m[1][0] * facing.y), kept((Exact)m[1][1] * facing.y), kept((Exact)m[1][2] * facing.y)};
    const float across = kept((Exact)kept((Exact)facing.x * m[0][0]) + by_y.x), along = kept((Exact)facing.x * m[0][1] + by_y.y);
    const float deep = kept((Exact)facing.x * m[0][2] + by_y.z + by_z.z);
    facing = {kept((Exact)across + by_z.x), kept((Exact)along + by_z.y), deep};
}
enum : uint32_t { MADE_READY = 0x58a7a0 };
uint8_t __fastcall body_met(TurnedBody *self, uint32_t, void *with, uint32_t how, Place *where, Place *facing) {
    g_repeats_zzzzzzzzzg++;
    tell(MADE_READY, self, how);
    if (!tell<uint8_t>(0xbcc740, self->its, with, where, facing, 0u, 0u)) return 0;
    hit_in_park(*self, *where, *facing);
    return 1;
}
uint8_t __fastcall body_met_from(TurnedBody *self, uint32_t, void *from, void *to, uint32_t how, Place *where, Place *facing) {
    g_repeats_zzzzzzzzzg++;
    tell(MADE_READY, self, how);
    if (!tell<uint8_t>(0xbcc4c0, self->its, from, to, where, facing)) return 0;
    hit_in_park(*self, *where, *facing);
    return 1;
}

// ---- 0x974140 ----
// How water is lit: which way the camera sees it, and the sky's light with as much of the sun's as comes from above.
enum : uint32_t { DRAWER = 0x13d0db8, WEATHER = 0x1103b6c };
template <uint32_t ALONG, uint32_t ACROSS_AT, uint32_t COLOUR> void __fastcall light_looked_up(uint8_t *self) {
    g_repeats_zzzzzzzzzg++;
    enum : uint32_t { GIVES_MATRIX = 0xb4, SKY = 0x130, SUN = 0x140, SUNS_WAY = 0x4261f0 };
    const Bits *const rows = ask<const Bits *>(at<void *>(DRAWER), GIVES_MATRIX, 1u);
    const auto column = [&](uint32_t k) { return Bits{in((void *)rows, k * 4), in((void *)rows, 0x10 + k * 4), in((void *)rows, 0x20 + k * 4)}; };
    in<Bits>(self, ALONG) = column(2);
    in<Bits>(self, ACROSS_AT) = column(0);
    Place way;
    tell(SUNS_WAY, at<void *>(WEATHER), &way);
    way = {-way.x, -way.y, -way.z};
    Exact strong = ((Exact)way.z + way.x) * 0.0f + way.y;
    if (strong < 0.0f) strong = 0.0f;
    uint8_t *const weather = at<uint8_t *>(WEATHER);
    const Place sky = in<Place>(weather, SKY), sun = in<Place>(weather, SUN);
    const uint32_t clear = in(weather, SUN + 0xc);
    const float red = kept((Exact)sky.x + kept(sun.x * strong)), green = kept((Exact)sky.y + kept(sun.y * strong));
    const Exact blue = strong * sun.z + sky.z;
    struct Colour { float red, green, blue; uint32_t clear; };
    in<Colour>(self, COLOUR) = {red > 1.0f ? 1.0f : red, green > 1.0f ? 1.0f : green, blue > 1.0f ? 1.0f : kept(blue), clear};
}

// ---- 0x89c480 ----
// The squares of the sky's coarsest sheet drawn, then what hangs in it.
struct Sheet { int32_t wide, deep; };
struct Hung {
    uint8_t unknown[0x390];
    const Sheet **sheets;
    int32_t sheet_count;
    uint8_t unknown_two[0x2c];
    uint8_t *things;
    int32_t thing_count;
};
static_assert(__builtin_offsetof(Hung, sheets) == 0x390 && __builtin_offsetof(Hung, things) == 0x3c4);
template <class F> void sky_drawn_by(Hung &self, void *camera, F square_drawn) {
    enum : uint32_t { ITS_MATRIX = 0x28, EYE = 0x14002c0, HAS_FAR = 0x1400306, FAR_OFF = 0x14002f8, IS_QUICK = 0x10edb80, IS_PLAIN = 0x1310e84, QUICKLY = 0x88e7b0, WELL = 0x88e200, THING_SIZE = 0x150 };
    void *const matrix = ask<void *>(camera, ITS_MATRIX);
    const Bits eye = at<Bits>(EYE);
    const float far_off = at<uint8_t>(HAS_FAR) ? at<float>(FAR_OFF) : -1.0f;
    const int32_t last = self.sheet_count - 1;
    for (int32_t row = 0; row < self.sheets[last]->deep; row++)
        for (int32_t column = 0; column < self.sheets[last]->wide; column++) square_drawn(last, column, row, matrix, &eye, far_off);
    const uint32_t how = at(IS_QUICK) && !at<uint8_t>(IS_PLAIN) ? QUICKLY : WELL;
    for (int32_t i = 0; i < self.thing_count; i++) ((void(__stdcall *)(void *, const Bits *, float, void *))how)(self.things + i * THING_SIZE, &eye, far_off, matrix);
}
void __fastcall hung_drawn(Hung *self, uint32_t, void *camera) {
    g_repeats_zzzzzzzzzg++;
    sky_drawn_by(*self, camera, [self](int32_t last, int32_t column, int32_t row, void *matrix, const Bits *eye, float far_off) { tell(0x8905d0, self, last, column, row, matrix, eye, far_off); });
}
void __fastcall hung_drawn_as(Hung *self, uint32_t, void *camera, uint32_t how) {
    g_repeats_zzzzzzzzzg++;
    sky_drawn_by(*self, camera, [self, how](int32_t last, int32_t column, int32_t row, void *matrix, const Bits *eye, float far_off) { tell(0x890b50, self, last, column, row, matrix, eye, far_off, how); });
}

// ---- 0x7b4570 ----
void __fastcall first_person_met(const ShownAll *self, uint32_t, const Ray *ray, uint8_t is_box_first) {
    g_repeats_zzzzzzzzzg++;
    first_met(*self, *ray, is_box_first, person_met);
}
void __fastcall first_animal_met(const ShownAll *self, uint32_t, const Ray *ray, uint8_t is_box_first) {
    g_repeats_zzzzzzzzzg++;
    first_met(*self, *ray, is_box_first, animal_met);
}
void __fastcall first_wild_one_met(const ShownAll *self, uint32_t, const Ray *ray, uint8_t is_box_first) {
    g_repeats_zzzzzzzzzg++;
    first_met(*self, *ray, is_box_first, wild_one_met);
}

// ---- 0xb76560 ----
// The middle of a square of the land.
enum : uint32_t { MIDDLE = 0x40, WHERE_TO = 0x50 };
void middle_found(uint8_t *self, int32_t column, int32_t row) {
    struct Corner { float x, y, z; uint32_t none; } corners[4];
    void *const grid = grid_known();
    for (uint32_t k = 0; k < 4; k++) tell(0x8c0100, grid, &corners[k], column, row, k);
    const auto &[a, b, c, d] = corners;
    const float near_z = kept((Exact)b.z + a.z), near_x = kept(((Exact)b.x + a.x) * 0.5f), far_z = kept(kept((Exact)d.z + c.z) * (Exact)0.5f), far_x = kept(((Exact)d.x + c.x) * 0.5f);
    const float x = kept((Exact)far_x + near_x), y = kept(((Exact)d.y + c.y) * 0.5f + ((Exact)b.y + a.y) * 0.5f);
    in<Place>(self, MIDDLE) = {kept((Exact)x * 0.5f), kept((Exact)y * 0.5f), kept(((Exact)near_z * 0.5f + far_z) * 0.5f)};
}
void __fastcall square_stood_on(uint8_t *self, uint32_t, int32_t column, int32_t row) {
    g_repeats_zzzzzzzzzg++;
    middle_found(self, column, row);
    in<Bits>(self, WHERE_TO) = {0, 0, 0};
}
void __fastcall square_left_for(uint8_t *self, uint32_t, int32_t column, int32_t row, const Bits *to) {
    g_repeats_zzzzzzzzzg++;
    middle_found(self, column, row);
    in<Bits>(self, WHERE_TO) = *to;
}

// ---- 0x70f4f0 ----
// A window's ground: a dark bar with a line under it and one beside it, and squares as on a chessboard.
void *lines() { return called<void *>(0x402f70); }
template <uint32_t GROUND> void __fastcall chessboard_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzg++;
    enum : uint32_t { FILLED = 0x694e90, REST = 0x6ace50, ACROSS_BOARD = 4, DOWN_BOARD = 3 };
    static const uint32_t GREY = 0xffa3a3a3, WHITE = 0xffffffff;
    void *const by = lines();
    const float tall = in<float>(self, Y1);
    const auto filled = [by](float left, float top, float right, float bottom, const uint32_t *colour) {
        const Rect its = {left, top, right, bottom};
        tell(FILLED, by, &its, colour);
    };
    filled(0, 0, in<float>(self, X1), tall, (const uint32_t *)GROUND);
    filled(0, 32, 170, 33, &GREY);
    filled(170, 0, 171, tall, &GREY);
    for (uint32_t column = 0; column < ACROSS_BOARD; column++)
        for (uint32_t row = 0; row < DOWN_BOARD; row++) {
            if ((column ^ row) & 1) continue;
            const float left = column * 32.0f + 172.0f, top = row * 32.0f;
            filled(left, top, left + 32.0f, top + 32.0f, &WHITE);
        }
    of(REST, self);
}

// ---- 0x91a330 ----
// A shape's corners and edges as another's.
struct Pair { uint32_t one, other; };
struct Edges { Pair *all; int32_t count; };
struct Corners {
    struct { Bits at; uint32_t unknown; } *all;
    int32_t count;
    Edges edges, other_edges;
};
void corners_copied(Corners &self, const Corners &from) {
    const int32_t count = from.count;
    tell(0x417a20, &self, count);
    for (int32_t i = 0; i < count; i++) self.all[i].at = from.all[i].at;
}
void edges_copied(Edges &self, const Edges &from) {
    const int32_t count = from.count;
    tell(0x46f560, &self, count);
    for (int32_t i = 0; i < count; i++) self.all[i] = from.all[i];
}
void __fastcall shape_copied(Corners *self, uint32_t, const Corners *from) {
    g_repeats_zzzzzzzzzg++;
    corners_copied(*self, *from);
    edges_copied(self->edges, from->edges);
    edges_copied(self->other_edges, from->other_edges);
}
void __fastcall outline_copied(Corners *self, uint32_t, const Corners *from) {
    g_repeats_zzzzzzzzzg++;
    corners_copied(*self, *from);
    edges_copied(self->edges, from->edges);
}

// ---- 0xa11810 ----
template <uint32_t ONE, uint32_t OTHER> void __fastcall one_of_two_heard(uint8_t *self) {   // where it stands
    g_repeats_zzzzzzzzzg++;
    enum : uint32_t { ITS_PLACE_AT = 0xb0, FOUND = 0x5a3350, NEAREST = 0x80, FARTHEST = 0x84, SOUND_SETTINGS = 0x13422c0, MADE = 0x47d160 };
    const char *const name = luck() < 0.5f ? words(ONE) : words(OTHER);
    uint32_t its;
    {
        Found found;
        its = in(tell<void *>(FOUND, &found, name, (uint32_t)TEXTS, 1u), 8);
    }
    uint8_t *sound = nullptr;
    if (void *const room = memory(SOUND_SIZE)) {
        const Place &there = in<Place>(self, ITS_PLACE_AT);
        const Place where = {there.x, kept(there.y), kept(there.z)}, still = {0, 0, 0};
        sound = tell<uint8_t *>(MADE, room, 0u, 0u, its, &where, &still, 0u);
    }
    sound[SOUND_IS_BEGUN + 3] = 1;
    sound_begun(sound);
    in<float>(in<void *>(sound, SOUND_ITS), NEAREST) = 10.0f;
    in(in<void *>(sound, SOUND_ITS), FARTHEST) = in(in<void *>(at<void *>(SOUND_SETTINGS), 0xc), 0x2c);
}

// ---- 0x9da260 ----
template <uint32_t FIRST, uint32_t SECOND, uint32_t THIRD, uint32_t OTHER> Block *__fastcall words_for(Block *to, uint32_t which) {
    g_repeats_zzzzzzzzzg++;
    static constexpr uint32_t KEPT_WORDS[] = {FIRST, SECOND, THIRD};
    *to = which < 3 ? wide_or_none(at<const uint16_t *>(KEPT_WORDS[which])) : wide_text(words(OTHER));
    return to;
}

// ---- 0x695220 ----
// A piece of a page to be drawn: taken from those that are free, given the sheet its rectangle fits on, and added after the last one (or put back when no sheet has room for it).
struct Sheets { uint32_t unknown[8]; float left, top, by_wide, by_deep, unknown_two[4]; };
static_assert(sizeof(Sheets) == 0x40);
struct PagePiece {
    uint32_t unknown[4], how;
    uint16_t number, next;   // (free ones and those to be drawn are chained by their numbers)
    uint32_t sheet;
    union {
        uint32_t colours[4];
        struct { int32_t letters; uint32_t letter_kind; float wide, deep; };
    };
    uint32_t colour;
    Rect where;
};
static_assert(sizeof(PagePiece) == 0x40 && __builtin_offsetof(PagePiece, colours) == 0x1c && __builtin_offsetof(PagePiece, where) == 0x30);
enum : uint32_t { PIECES = 0x12f84cc, PIECES_MANY = 0x12f84d0, FREE_PIECE = 0x10eedb4, FIRST_PIECE = 0x10eedcc, LAST_PIECE = 0x10eedce, SHEETS = 0x12f8614, SHEETS_MANY = 0x12f861c };
enum : uint16_t { NO_PIECE = 0xffff };
PagePiece &page_piece(uint32_t which) { return at<PagePiece *>(PIECES)[which]; }
PagePiece *piece_taken(const Rect *where, const uint32_t *within, bool is_coloured) {
    enum : uint32_t { MORE = 0x100 };
    uint16_t which = at<uint16_t>(FREE_PIECE);
    if (which == NO_PIECE) {
        const uint32_t before = at(PIECES_MANY), after = before + MORE;
        tell(0x6930b0, (void *)PIECES, after);
        for (uint32_t i = before; i < after; i++) page_piece(i).number = (uint16_t)i, page_piece(i).next = (uint16_t)(i + 1);
        page_piece(after - 1).next = NO_PIECE;
        which = (uint16_t)before;
    }
    PagePiece &its = page_piece(which);
    const uint16_t next = its.next;
    at<uint16_t>(FREE_PIECE) = next;
    if (tell<uint8_t>(0x691d80, (void *)SHEETS, where, 0u, within, &its, 0u, is_coloured ? its.colours : nullptr, &its.sheet)) return &its;
    its.next = next;
    at<uint16_t>(FREE_PIECE) = its.number;
    return nullptr;
}
void piece_added(PagePiece &its) {
    if (at<uint16_t>(FIRST_PIECE) == NO_PIECE) at<uint16_t>(FIRST_PIECE) = its.number;
    else page_piece(at<uint16_t>(LAST_PIECE)).next = its.number;
    at<uint16_t>(LAST_PIECE) = its.number;
    its.next = NO_PIECE;
}
void __stdcall one_colour_filled(const Rect *where, const uint32_t *colour) {
    g_repeats_zzzzzzzzzg++;
    PagePiece *const its = piece_taken(where, nullptr, false);
    if (!its) return;
    *(uint8_t *)&its->how = 0;
    for (uint32_t &corner : its->colours) corner = *colour;
    piece_added(*its);
}
void __stdcall colours_filled(const Rect *where, const uint32_t *colours) {
    g_repeats_zzzzzzzzzg++;
    PagePiece *const its = piece_taken(where, colours, true);
    if (!its) return;
    *(uint8_t *)&its->how = 0;
    piece_added(*its);
}
struct Lettering { uint32_t unknown[2], kind; uint32_t unknown_two[6]; float size; };
static_assert(__builtin_offsetof(Lettering, size) == 0x24);
enum LetterFlags : uint32_t { IS_WORDS = 2, IS_ALONG_LINE = 0x1000, IS_SHADED = 0x8000, WAY = 13 };
int32_t letters_kept(const Block &text) {   // after those of the other pieces
    enum : uint32_t { USED = 0x12f84c0, ROOM = 0x12f8600, LETTERS = 0x12f85fc, MORE = 0x1000 };
    const int32_t from = at<int32_t>(USED), used = text->length + from + 1;
    at<int32_t>(USED) = used;
    if (used > at<int32_t>(ROOM)) tell(0x493860, (void *)LETTERS, at<int32_t>(ROOM) + MORE);
    for (uint32_t i = 0; i < text->length; i++) at<uint16_t *>(LETTERS)[from + i] = text->wide[i];
    at<uint16_t *>(LETTERS)[text->length + from] = 0;
    return from;
}
void words_set(PagePiece &its, const Lettering &self, const Block &text, const uint32_t *colour, uint32_t kind, float wide, float deep) {
    its.letters = letters_kept(text);
    its.letter_kind = kind ? kind : self.kind;
    its.wide = wide > 0.0f ? wide : self.size;
    its.deep = deep > 0.0f ? deep : self.size;
    its.colour = *colour;
}
void sized_on(PagePiece &its, const Sheets &sheet, uint32_t way) {
    const float wide = its.wide, deep = its.deep;
    if (way < 2) its.wide = kept((Exact)wide * sheet.by_deep), its.deep = kept((Exact)deep * sheet.by_wide);
    else if (way < 4) its.wide = kept((Exact)wide * sheet.by_wide), its.deep = kept((Exact)deep * sheet.by_deep);
}
Sheets &last_sheet() { return at<Sheets *>(SHEETS)[(int32_t)at(SHEETS_MANY) - 1]; }
float across_on(const Sheets &sheet, float x) { return kept((Exact)x * sheet.by_wide + sheet.left); }
float down_on(const Sheets &sheet, float y) { return kept((Exact)y * sheet.by_deep + sheet.top); }
void __fastcall words_in(Lettering *self, uint32_t, const Rect *where, const Block *text, const uint32_t *colour, uint32_t kind, float wide, float deep, uint32_t across, uint32_t down, uint8_t is_shaded, uint32_t way) {
    g_repeats_zzzzzzzzzg++;
    PagePiece *const its = piece_taken(where, nullptr, false);
    if (!its) return;
    const Sheets &sheet = last_sheet();
    const uint32_t how = ((((across & ~0x3cu) | down * 4) << 8 | (its->how & ~0x3ffdu)) & ~0x4000u) | way << WAY | IS_WORDS;
    its->how = is_shaded ? how | IS_SHADED : how & ~IS_SHADED;
    words_set(*its, *self, *text, colour, kind, wide, deep);
    its->where = {across_on(sheet, where->left), down_on(sheet, where->top), across_on(sheet, where->right), down_on(sheet, where->bottom)};
    sized_on(*its, sheet, way);
    piece_added(*its);
}
void __fastcall words_along(Lettering *self, uint32_t, const Rect *where, const Block *text, const uint32_t *colour, uint32_t kind, float wide, float deep, float line, uint32_t across, uint8_t is_shaded, uint32_t way) {
    g_repeats_zzzzzzzzzg++;
    PagePiece *const its = piece_taken(where, nullptr, false);
    if (!its) return;
    const Sheets &sheet = last_sheet();
    const uint32_t how = (((its->how & ~0x3fdu) | across << 8) & ~0x6c00u) | way << WAY | IS_WORDS | IS_ALONG_LINE;
    its->how = is_shaded ? how | IS_SHADED : how & ~IS_SHADED;
    words_set(*its, *self, *text, colour, kind, wide, deep);
    if (way < 2) its->where = {across_on(sheet, where->left), down_on(sheet, line), across_on(sheet, where->right), down_on(sheet, line)};
    else if (way < 4) its->where = {across_on(sheet, line), down_on(sheet, where->top), across_on(sheet, line), down_on(sheet, where->bottom)};
    sized_on(*its, sheet, way);
    piece_added(*its);
}

// ---- 0xa92360 ----
// How much higher one goes for each step that the pointer moves up, where it points at that height.
Exact metres_a_step(const float *pointer, int32_t height, float least) {
    enum : uint32_t { RAY = 0xcd79c0, ON_PAGE = 0xcd7dc0 };
    struct Ray { float x, y, z; uint32_t none; } from, way;
    from.none = way.none = NO_NUMBER;
    struct OnPage { float x, y; };
    uint8_t *const camera = camera_now();
    made_known(called<void *>(0x40a090));
    void *const page = at<void *>(PAGE);
    const OnPage size = {kept(wide(page)), kept(high(page))};
    const float y = kept(((Exact)pointer[1] + pointer[1] - size.y) / size.y), x = kept(((Exact)pointer[0] + pointer[0] - size.x) / size.x);
    tell(RAY, camera, x, y, &from, &way);
    const float fewest = kept((Exact)size.y * least), level = kept((Exact)height * 1.0f + 0.25f);
    if (way.y < -0.001f && from.y > level) {
        const Exact far_off = ((Exact)level - from.y) / way.y;
        const float right = kept(way.x * far_off), up = kept(way.y * far_off), along = kept(way.z * far_off);
        const Place above = {kept((Exact)right + from.x), kept((Exact)kept((Exact)up + from.y) + 1.0f), kept((Exact)from.z + along)};
        OnPage there;
        if (tell<uint8_t>(ON_PAGE, camera, &there, &above, &size)) {
            const Exact moved = (Exact)there.y - pointer[1];
            if (moved > fewest) return 1.0f / moved;
        }
    }
    return 1.0f / (Exact)fewest;
}
Exact __fastcall metres_a_step_now(void *, uint32_t, const float *pointer) {
    g_repeats_zzzzzzzzzg++;
    return metres_a_step(pointer, at<int32_t>(0x13cdf88), 0.02f);
}
Exact __fastcall metres_a_step_here(void *self, uint32_t, const float *pointer) {
    g_repeats_zzzzzzzzzg++;
    return metres_a_step(pointer, in<int32_t>(self, 0x1bc), 0.005f);
}

// ---- 0xbf7200 ----
// Rings drawn about a place, one for each axis.
struct Rings {
    Place up, forward, right;
    Rings(const float *turn, float size) {
        const auto row = [&](uint32_t k) { return Place{kept((Exact)size * turn[k]), kept((Exact)size * turn[k + 1]), kept((Exact)size * turn[k + 2])}; };
        up = row(8), forward = row(4), right = row(0);
    }
};
bool rings_seen(void *self, const Bits *where, float size) {   // and the drawer made ready for them
    enum : uint32_t { LOOKER_OF = 0xbd6e10, IS_SEEN = 0xc, PLACED_AS = 0xb8, DRAWN_WITH = 0xac, HOW = 0x13d28a0, WITH = 0x13d0e34 };
    if (!ask<uint8_t>(of<void *>(LOOKER_OF, self), IS_SEEN, where, size)) return false;
    Matrix matrix = UNMOVED;
    *(Bits *)&((uint32_t *)&matrix)[12] = *where;
    ask(self, PLACED_AS, 0u, &matrix);
    ask(self, DRAWN_WITH, at(HOW), at(WITH));
    return true;
}
void ring_drawn(void *self, const Place &one, const Place &other, uint32_t colour) { ((void(__fastcall *)(void *, const Place *, const Place *, uint32_t))0xbf6ff0)(self, &one, &other, colour); }
void __fastcall coloured_rings(void *self, const float *turn, const Bits *where, float size, uint8_t is_second, uint8_t is_first, uint8_t is_third) {
    g_repeats_zzzzzzzzzg++;
    enum : uint32_t { RED = 0x10f2e40, GREEN = 0x10f2e48, BLUE = 0x10f2e50 };
    if (!rings_seen(self, where, size)) return;
    const Rings its(turn, size);
    if (is_first) ring_drawn(self, its.up, its.forward, at(RED));
    if (is_second) ring_drawn(self, its.up, its.right, at(GREEN));
    if (is_third) ring_drawn(self, its.forward, its.right, at(BLUE));
}
void __fastcall rings_of(void *self, const float *turn, const Bits *where, float size, uint32_t colour, uint8_t is_second, uint8_t is_first, uint8_t is_third) {
    g_repeats_zzzzzzzzzg++;
    if (!rings_seen(self, where, size)) return;
    const Rings its(turn, size);
    if (is_first) ring_drawn(self, its.up, its.right, colour);
    if (is_second) ring_drawn(self, its.up, its.forward, colour);
    if (is_third) ring_drawn(self, its.forward, its.right, colour);
}

// ---- 0xbb7ea0 ----
// A turn between two others, quickly: straight from one to the other, the time bent so that it goes as evenly as it can.
struct Quarter { float x, y, z, w; };
const float NOTHING = 1.17549435e-38f;
Exact along_both(const Quarter &a, const Quarter &b) { return ((Exact)a.x * b.x + (Exact)a.z * b.z) + (Exact)a.y * b.y + (Exact)b.w * a.w; }
Quarter *turned_between(Quarter *to, const Quarter &from, const Quarter &other, float time) {
    const Exact alike = along_both(from, other);
    if (alike < 0.0f) {   // the long way round: the slow way
        ((void(__fastcall *)(Quarter *, const Quarter *, const Quarter *, float))0xc2f650)(to, &from, &other, time);
        return to;
    }
    const Exact apart = 1.0f - alike * 0.9f, bent = apart * apart * 0.45f, twice = bent + bent;
    const Exact much = ((-bent - twice + twice * time) * time + (bent + 1.0f)) * time;
    const float x = kept((Exact)kept(((Exact)other.x - from.x) * much) + from.x);
    const float z = kept((Exact)kept(kept((Exact)other.z - from.z) * much) + from.z);
    const Exact y = ((Exact)other.y - from.y) * much + from.y, w = (Exact)kept(kept((Exact)other.w - from.w) * much) + from.w;
    const Exact length = root((w * w + (Exact)z * z) + y * y + (Exact)x * x);
    if (!(length > NOTHING)) return *to = {0, 0, 0, 1}, to;
    const Exact by = 1.0f / length;
    *to = {kept(x * by), kept(y * by), kept(z * by), kept(w * by)};
    return to;
}
Quarter *__fastcall turn_between(Quarter *to, const Quarter *from, const Quarter *other, float time) {
    g_repeats_zzzzzzzzzg++;
    return turned_between(to, *from, *other, time);
}
Quarter *__fastcall turn_at_time(Quarter *to, const Quarter *from, const Quarter *other, float time) {
    g_repeats_zzzzzzzzzg++;
    struct Words { uint32_t all[4]; };
    if (time <= NOTHING) return *(Words *)to = *(const Words *)from, to;
    if (time >= 1.0f) return *(Words *)to = *(const Words *)other, to;
    return turned_between(to, *from, *other, time);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x852650[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x0c, 0x85, 0xc9, 0x7c, 0x09, 0xb8, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZG::RowMoreSmall", 0x852650, first_0x852650, (&one_row_more<3, 0x850a80, 0x850c10>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x852c60[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x0c, 0x85, 0xc9, 0x7c, 0x09, 0xb8, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZG::RowMoreMiddle", 0x852c60, first_0x852c60, (&one_row_more<5, 0x8510b0, 0x851240>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x852e90[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x0c, 0x85, 0xc9, 0x7c, 0x09, 0xb8, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZG::RowMoreLarge", 0x852e90, first_0x852e90, (&one_row_more<6, 0x8512c0, 0x851450>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x852740[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x56, 0x0c, 0x8d, 0x5a, 0xff, 0x85, 0xdb, 0x89};
REWRITE("RepeatsZZZZZZZZZG::RowFewerSmall", 0x852740, first_0x852740, (&one_row_fewer<3, 0x850a80, 0x850c10>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x852d60[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x56, 0x0c, 0x8d, 0x5a, 0xff, 0x85, 0xdb, 0x89};
REWRITE("RepeatsZZZZZZZZZG::RowFewerMiddle", 0x852d60, first_0x852d60, (&one_row_fewer<5, 0x8510b0, 0x851240>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x852f90[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x56, 0x0c, 0x8d, 0x5a, 0xff, 0x85, 0xdb, 0x89};
REWRITE("RepeatsZZZZZZZZZG::RowFewerLarge", 0x852f90, first_0x852f90, (&one_row_fewer<6, 0x8512c0, 0x851450>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x58a8b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x8b, 0x45, 0x0c, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZG::BodyMet", 0x58a8b0, first_0x58a8b0, (&body_met), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x58aa30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x8b, 0x45, 0x10, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZG::BodyMetFrom", 0x58aa30, first_0x58aa30, (&body_met_from), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x974140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x3c, 0x56, 0x8b, 0xf1, 0x8b, 0x0d};
REWRITE("RepeatsZZZZZZZZZG::WaterLit", 0x974140, first_0x974140, (&light_looked_up<0x1c, 0x2c, 0x3c>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x975660[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x3c, 0x56, 0x8b, 0xf1, 0x8b, 0x0d};
REWRITE("RepeatsZZZZZZZZZG::WaterLitOther", 0x975660, first_0x975660, (&light_looked_up<0xc, 0x1c, 0x2c>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x89c480[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZG::HungDrawn", 0x89c480, first_0x89c480, (&hung_drawn), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x89c5f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZG::HungDrawnAs", 0x89c5f0, first_0x89c5f0, (&hung_drawn_as), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x7b4570[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x8b, 0xd9, 0x8b, 0x4b};
REWRITE("RepeatsZZZZZZZZZG::FirstPersonMet", 0x7b4570, first_0x7b4570, (&first_person_met), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xb5c450[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x8b, 0xd9, 0x8b, 0x4b};
REWRITE("RepeatsZZZZZZZZZG::FirstAnimalMet", 0xb5c450, first_0xb5c450, (&first_animal_met), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xb76560[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZG::SquareStoodOn", 0xb76560, first_0xb76560, (&square_stood_on), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xb766d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZG::SquareLeftFor", 0xb766d0, first_0xb766d0, (&square_left_for), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x70f4f0[] = {0x83, 0xec, 0x24, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0x72, 0x3a, 0xcf, 0xff};
REWRITE("RepeatsZZZZZZZZZG::ChessboardDrawn", 0x70f4f0, first_0x70f4f0, (&chessboard_drawn<0x10ef65c>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xaa6280[] = {0x83, 0xec, 0x24, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0xe2, 0xcc, 0x95, 0xff};
REWRITE("RepeatsZZZZZZZZZG::ChessboardDrawnOther", 0xaa6280, first_0xaa6280, (&chessboard_drawn<0x10f25f8>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x91a330[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x18, 0x8b, 0x5e, 0x04, 0x57};
REWRITE("RepeatsZZZZZZZZZG::ShapeCopied", 0x91a330, first_0x91a330, (&shape_copied), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x91a4a0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x18, 0x8b, 0x5e, 0x04, 0x57};
REWRITE("RepeatsZZZZZZZZZG::OutlineCopied", 0x91a4a0, first_0x91a4a0, (&outline_copied), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xa11810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3b, 0x9c, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZG::OneOfTwoHeard", 0xa11810, first_0xa11810, (&one_of_two_heard<0xf87c88, 0xf87c80>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xa19140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x6b, 0xa2, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZG::OneOfTwoHeardOther", 0xa19140, first_0xa19140, (&one_of_two_heard<0xf87f48, 0xf87f3c>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x9da260[] = {0x6a, 0xff, 0x68, 0x5c, 0x56, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZG::WordsFor", 0x9da260, first_0x9da260, (&words_for<0x1305808, 0x1305798, 0x12f935c, 0xf8521c>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x9da430[] = {0x6a, 0xff, 0x68, 0x9c, 0x56, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZG::WordsForOther", 0x9da430, first_0x9da430, (&words_for<0x12fca10, 0x1300718, 0x13006c4, 0xf8527c>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x694e90[] = {0x56, 0x57, 0x66, 0x8b, 0x3d, 0xb4, 0xed, 0x0e, 0x01, 0x66, 0x81, 0xff, 0xff, 0xff};
REWRITE("RepeatsZZZZZZZZZG::OneColourFilled", 0x694e90, first_0x694e90, (&one_colour_filled), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x694fb0[] = {0x56, 0x57, 0x66, 0x8b, 0x3d, 0xb4, 0xed, 0x0e, 0x01, 0x66, 0x81, 0xff, 0xff, 0xff};
REWRITE("RepeatsZZZZZZZZZG::ColoursFilled", 0x694fb0, first_0x694fb0, (&colours_filled), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x695220[] = {0x51, 0x53, 0x56, 0x57, 0x66, 0x8b, 0x3d, 0xb4, 0xed, 0x0e, 0x01, 0x66, 0x81, 0xff};
REWRITE("RepeatsZZZZZZZZZG::WordsIn", 0x695220, first_0x695220, (&words_in), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x6954f0[] = {0x51, 0x53, 0x56, 0x57, 0x66, 0x8b, 0x3d, 0xb4, 0xed, 0x0e, 0x01, 0x66, 0x81, 0xff};
REWRITE("RepeatsZZZZZZZZZG::WordsAlong", 0x6954f0, first_0x6954f0, (&words_along), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xa92360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x78, 0xa1, 0xa8, 0x29, 0x34, 0x01};
REWRITE("RepeatsZZZZZZZZZG::MetresAStep", 0xa92360, first_0xa92360, (&metres_a_step_now), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xa99c10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xa1, 0xa8, 0x29, 0x34, 0x01};
REWRITE("RepeatsZZZZZZZZZG::MetresAStepHere", 0xa99c10, first_0xa99c10, (&metres_a_step_here), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xbf7200[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf2};
REWRITE("RepeatsZZZZZZZZZG::ColouredRings", 0xbf7200, first_0xbf7200, (&coloured_rings), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xbf73a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf2};
REWRITE("RepeatsZZZZZZZZZG::RingsOf", 0xbf73a0, first_0xbf73a0, (&rings_of), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xbb7ea0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x2c, 0xd9, 0x02, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZG::TurnBetween", 0xbb7ea0, first_0xbb7ea0, (&turn_between), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xbb8000[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x2c, 0xd9, 0x45, 0x0c, 0x56, 0xd8};
REWRITE("RepeatsZZZZZZZZZG::TurnAtTime", 0xbb8000, first_0xbb8000, (&turn_at_time), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0xb6d680[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x8b, 0xd9, 0x8b, 0x4b};
REWRITE("RepeatsZZZZZZZZZG::FirstWildOneMet", 0xb6d680, first_0xb6d680, (&first_wild_one_met), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x851c90[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x0c, 0x85, 0xc9, 0x7c, 0x09, 0xb8, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZG::RowMoreWord", 0x851c90, first_0x851c90, (&one_row_more<1, 0x850030, 0x8501c0>), &g_repeats_zzzzzzzzzg);
static const uint8_t first_0x852480[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x0c, 0x85, 0xc9, 0x7c, 0x09, 0xb8, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZG::RowMorePair", 0x852480, first_0x852480, (&one_row_more<2, 0x850870, 0x850a00>), &g_repeats_zzzzzzzzzg);
