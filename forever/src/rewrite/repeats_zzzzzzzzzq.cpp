// More groups of near-alike functions: the one that stands best in sight, the two ends of a track, a shader made from its text, whether water or land now
// hides part of something drawn, lines and triangles drawn at once, what a ray meets in a tree of squares, land made level from corner to corner
// (tested by tools/equiv/tests/repeats_zzzzzzzzzq.inc).
#include "exact_math.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzq;

// ---- 0x7b2560 ----
// The one that stands best in sight: near enough, and in the way that is looked; those of a better kind before others.
struct InSight {
    void *best;
    float how_far_round;
    int32_t how_good;
    const void *looker, *lookers_own;
    const Place *from, *way;
    float farthest, least_ahead;

    enum At : uint32_t { ITS_PLACE = 0x80, KIND = 0x120, DOES = 0x190 };
    static int32_t how_good_is(void *its) {
        enum : uint32_t { LAST_PLAIN = 2, BEST = 3, GOOD = 7, IS_BUSY = 8 };
        const uint8_t kind = in<uint8_t>(its, KIND);
        return kind <= LAST_PLAIN ? in(its, DOES) == IS_BUSY : kind == BEST ? 3 : kind == GOOD ? 2 : 0;
    }
    void looked_at(void *const *which) {
        enum : uint32_t { GUEST = 0x130654c, OWNER_OF = 0x758b10 };
        void *const its = *which;
        if (its == looker) return;
        if (lookers_own)
            if (void *const guest = find_interface((uint8_t *)which - 0xc, (const int32_t *)GUEST))
                if (of<const void *>(OWNER_OF, guest) == lookers_own) return;
        const Place &there = in<const Place>(its, ITS_PLACE);
        const float x = kept((Exact)there.x - from->x), y = kept((Exact)there.y - from->y);
        const Exact z_off = (Exact)there.z - from->z;
        const float z = kept(z_off);
        const Exact away = root((z_off * z + (Exact)y * y) + (Exact)x * x);
        const float far_off = kept(away);
        if (!(away > 0.5f) || !(far_off <= farthest)) return;
        const Exact ahead = (((Exact)z * way->z + (Exact)y * way->y) + (Exact)x * way->x) / far_off;
        if (!(ahead > least_ahead)) return;
        const float round = kept(ahead);
        const int32_t good = how_good_is(its);
        if (best && good <= how_good && (good != how_good || !(round < how_far_round))) return;
        best = its, how_far_round = round, how_good = good;
    }
};
static_assert(sizeof(InSight) == 0x24);
void __thiscall looked_at(InSight *self, void *const *which, uint32_t, uint32_t, uint32_t) {
    g_repeats_zzzzzzzzzq++;
    self->looked_at(which);
}
struct InSightWithin { Place low, high; InSight *sight; };
void __thiscall looked_at_within(InSightWithin *self, void *const *which, const Place *low, const Place *high, uint8_t is_cut) {   // (only what is partly in the box, when that isn't known)
    g_repeats_zzzzzzzzzq++;
    if (is_cut) {
        const auto meets = [&](float Place::*side) { return low->*side <= self->high.*side && high->*side >= self->low.*side; };
        if (!meets(&Place::x) || !meets(&Place::y) || !meets(&Place::z)) return;
    }
    self->sight->looked_at(which);
}

// ---- 0x58be60 ----
// Where a track begins or ends, in the park: by the first or the last point of its first piece with any.
struct TrackPoint { Place at, in_way, out_way; };
struct TrackPoints { int32_t many; TrackPoint *all; };
struct TrackEnds { void *unknown, *track; };
enum : uint32_t { TRACK_FIRST = 0x5d4f10, TRACK_LAST = 0x5d4f70 };
template <bool LAST> Place *__thiscall track_end_place(const TrackEnds *self, Place *to, uint32_t) {
    g_repeats_zzzzzzzzzq++;
    enum : uint32_t { KIND = 0x94, FLAGS = 0x18, HAS_LINES = 0x400000, LINES_MANY = 0xe4, LINES = 0xe8, AS_IT_STANDS = 0x5c0720 };
    for (uint8_t *piece = of<uint8_t *>(LAST ? TRACK_LAST : TRACK_FIRST, self->track); piece; piece = LAST ? piece_after(piece) : piece_before(piece)) {
        void *const kind = ask<void *>(piece + 0x40, KIND);
        const TrackPoints *const line = in(kind, FLAGS) & HAS_LINES && in<int32_t>(kind, LINES_MANY) >= 2 ? in<const TrackPoints *>(kind, LINES) : nullptr;
        if (line) {
            const Place its = line->all[LAST ? line->many - 1 : 0].at;
            Matrix room;
            const Matrix &pose = *tell<const Matrix *>(AS_IT_STANDS, piece, &room);
            const Exact z = (((Exact)its.y * pose[6] + (Exact)its.x * pose[2]) + (Exact)its.z * pose[10]) + pose[14];
            const Exact y = (((Exact)its.y * pose[5] + (Exact)its.x * pose[1]) + (Exact)its.z * pose[9]) + pose[13];
            const Exact x = (((Exact)its.y * pose[4] + (Exact)its.z * pose[8]) + (Exact)its.x * pose[0]) + pose[12];
            *to = {kept(x), kept(y), kept(z)};
            return to;
        }
        if (piece == of<uint8_t *>(LAST ? TRACK_FIRST : TRACK_LAST, self->track)) break;
    }
    *to = {0, 0, 0};
    return to;
}

// ---- 0x58af90 ----
// Which way a line goes out at one of its ends, as it is turned now.
struct TurnedLine { uint32_t unknown; const TrackPoints *line; uint32_t unknown_two[2]; float rows[4][4]; };
static_assert(__builtin_offsetof(TurnedLine, rows) == 0x10);
template <bool LAST> Place *__thiscall line_end_way(TurnedLine *self, Place *to, uint32_t when) {
    g_repeats_zzzzzzzzzq++;
    tell(0x58a7a0, self, when);
    const TrackPoint &end = LAST ? self->line->all[self->line->many - 1] : self->line->all[0];
    const Place &its = LAST ? end.in_way : end.out_way;
    const Place way = {-its.x, -its.y, -its.z};
    const auto &m = self->rows;
    const Place by_z = {kept((Exact)m[2][0] * way.z), kept((Exact)m[2][1] * way.z), kept((Exact)m[2][2] * way.z)};
    const Place by_y = {kept((Exact)m[1][0] * way.y), kept((Exact)m[1][1] * way.y), kept((Exact)m[1][2] * way.y)};
    const float x = kept((Exact)kept((Exact)way.x * m[0][0]) + by_y.x), y = kept((Exact)way.x * m[0][1] + by_y.y);
    const Exact z = (Exact)way.x * m[0][2] + by_y.z;
    *to = {kept((Exact)x + by_z.x), kept((Exact)y + by_z.y), kept(z + by_z.z)};
    return to;
}

// ---- 0xcb1d50 ----
// A shader made from its text; what is said of it when that can't be done is told with the text.
template <class T = uint32_t, class... As> T shaped(void *thing, uint32_t which, As... as) { return ((T(__stdcall *)(void *, As...))(*(void ***)thing)[which / 4])(thing, as...); }
const char *ended_letters(Block &text) {   // (always with an end to them)
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
enum Given : uint32_t { ITS_WORDS = 0xc, LET_GO = 8 };
uint8_t shader_kept(void *self, Block &text, uint32_t problem, void *made, void *says, void **to) {
    if (!problem && made) {
        if (says) shaped(says, LET_GO);
        *to = made;
        return 1;
    }
    if (says) {
        const char *const letters = ended_letters(text);
        tell(0xcba1d0, self, letters, shaped<const char *>(says, ITS_WORDS));
        shaped(says, LET_GO);
    }
    if (made) shaped(made, LET_GO);
    return 0;
}
uint8_t __thiscall shader_put_together(void *self, Block *text, void **to) {
    g_repeats_zzzzzzzzzq++;
    void *made = nullptr, *says = nullptr;
    const uint32_t length = (*text)->length;
    const char *const letters = ended_letters(*text);
    const uint32_t problem = ((uint32_t(__stdcall *)(const char *, uint32_t, const void *, void *, uint32_t, void **, void **))0xcf6275)(letters, length, nullptr, nullptr, 0, &made, &says);
    return shader_kept(self, *text, problem, made, says, to);
}
uint8_t __thiscall shader_made(void *self, void *whose, const char *for_what, Block *text, void **to) {
    g_repeats_zzzzzzzzzq++;
    enum : uint32_t { FINDS_FILES = 0xfc0ad8, MAIN = 0xf71b4c };
    struct { uint32_t table; void *whose; } finds = {FINDS_FILES, whose};   // (the files it asks for)
    void *made = nullptr, *says = nullptr;
    const uint32_t length = (*text)->length;
    const char *const letters = ended_letters(*text);
    typedef uint32_t(__stdcall *Maker)(const char *, uint32_t, const void *, void *, const char *, const char *, uint32_t, void **, void **, void **);
    const uint32_t problem = ((Maker)0xcf6822)(letters, length, nullptr, &finds, words(MAIN), for_what, 0, &made, &says, nullptr);
    return shader_kept(self, *text, problem, made, says, to);
}

// ---- 0x88dc60 ----
// Whether something drawn stands otherwise in water or in the land than it did: which water, whether its top is out of it, and how deep.
struct Drawn {
    enum Flags : uint32_t { IS_DEPTH_SHOWN = 1, IS_PARTLY_OUT = 8 };
    uint32_t flags, unknown;
    void *looks;
    void *model;
    Place first;
    uint32_t others[4];
    uint32_t unknown_two;
    Matrix pose;
    uint32_t some[4];
    uint32_t unknown_three[0x26];
    uint32_t more;
    uint32_t unknown_four[5];
    void *water;
    float deep;
    uint32_t last[2];
};
static_assert(__builtin_offsetof(Drawn, pose) == 0x30 && __builtin_offsetof(Drawn, some) == 0x70 && __builtin_offsetof(Drawn, more) == 0x118 && __builtin_offsetof(Drawn, water) == 0x130 && __builtin_offsetof(Drawn, last) == 0x138);
struct InWater {
    uint8_t *water;
    bool is_partly_out, is_depth_known;
    float deep;
    bool is_otherwise(const Drawn &its) const { return is_moved(its) || (is_depth_known && !(its.deep == deep)); }
    bool is_moved(const Drawn &its) const { return water != its.water || is_partly_out != ((its.flags & Drawn::IS_PARTLY_OUT) != 0); }
};
bool is_depth_drawn(const Drawn &its) {   // (by newer looks only)
    enum : uint32_t { ITS = 0xc, VERSION = 0xff000000, DEPTH = 0x34 };
    void *const looks = in<void *>(its.looks, ITS);
    return (int32_t)(in(looks, 0) & VERSION) >= 0x1000000 && in(looks, DEPTH);
}
InWater in_water(const Drawn &its) {
    enum : uint32_t { BOX_OF = 0x864620, WATER = 0x436770, WATER_AT = 0x93dbf0, SQUARES = 0x24, SQUARE_SIZE = 0x18, SURFACE = 0x30 };
    Place low, high;
    ((void(__fastcall *)(void *, Place *, Place *, const Matrix *))BOX_OF)(its.model, &low, &high, &its.pose);
    const float x = kept(((Exact)high.x + low.x) * 0.5f), z = kept(((Exact)high.z + low.z) * 0.5f);
    uint8_t *const grid = grid_known();
    const auto square = [grid](float at, Grid from, Grid size) { return whole(kept(below(kept(((Exact)at - in<float>(grid, from)) / in<float>(grid, size))))); };
    const int32_t column = square(x, LEFT, WIDE), row = square(z, FRONT, DEEP);
    float ground = 200000000.0f;
    if (row >= 0 && column >= 0 && row < grid[ALONG] && column < grid[ACROSS]) {
        const float *const corners = (const float *)(in<uint8_t *>(grid, SQUARES) + (row * grid[ACROSS] + column) * SQUARE_SIZE);
        ground = corners[0];
        for (uint32_t i = 1; i < 4; i++)
            if (ground > corners[i]) ground = corners[i];
    }
    float surface;
    uint8_t is_all;
    InWater in_it = {tell<uint8_t *>(WATER_AT, called<void *>(WATER), column, row, &surface, &is_all), false, false, its.deep};
    if (!in_it.water) return in_it;
    if (high.y < ground || low.y >= surface) {
        in_it.water = nullptr;
        return in_it;
    }
    in_it.is_partly_out = high.y > surface;
    if (its.flags & Drawn::IS_DEPTH_SHOWN && is_depth_drawn(its)) {
        in_it.is_depth_known = true;
        in_it.deep = kept((Exact)in<float>(in_it.water, SURFACE) - its.pose[13]);
    }
    return in_it;
}
uint8_t __stdcall is_otherwise_in_water(const Drawn *its) {
    g_repeats_zzzzzzzzzq++;
    return in_water(*its).is_otherwise(*its);
}
void __thiscall drawn_in_water(void *self, Drawn *its) {
    g_repeats_zzzzzzzzzq++;
    enum : uint32_t { TAKEN_OUT = 0x89e620, PUT_IN = 0x89d190, LOOKS_AGAIN = 0x88d700 };
    const InWater now = in_water(*its);
    if (is_depth_drawn(*its)) {
        if (!now.is_otherwise(*its)) return;
        tell(TAKEN_OUT, self, its);
        const uint32_t flags = its->flags;
        const auto bit = [flags](uint32_t which) { return flags >> which & 0xffffff01; };
        tell(PUT_IN, self, its, its->unknown, its->model, its->others[3], &its->pose, &its->first, its->others[0], its->others[1], its->others[2], its->more, its->some[0], its->some[1], its->some[2], its->some[3],
             its->deep, its->last[0], its->last[1], bit(1), bit(2));
        return;
    }
    if (!now.is_moved(*its)) return;
    its->water = now.water;
    its->flags = (its->flags & ~(uint32_t)Drawn::IS_PARTLY_OUT) | (now.is_partly_out ? Drawn::IS_PARTLY_OUT : 0);
    tell(LOOKS_AGAIN, self, its);
}

// ---- 0xbf8a50 ----
// A line or a triangle drawn at once, flat on the screen.
struct ScreenPoint { uint32_t x, y; };
struct ScreenCorner { uint32_t x, y, z, one, colour; };
template <uint32_t MANY, uint32_t HOW> void drawn_flat(void *screen, const ScreenCorner (&corners)[MANY]) {
    enum : uint32_t { CORNERS_MADE = 0xbec340, PARTS = 0x202, ONCE = 3, OPENED = 8, CLOSED = 0xc, SHAPE_MADE = 0xbe8fe0, ALL_IN_ORDER = 0x40000000, LOOKS = 0xac, NO_PICTURE = 0x13d28a0, NO_SHADE = 0x13d0e34, DRAWS = 0x44 };
    void *const held = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))CORNERS_MADE)(MANY, PARTS, ONCE);
    ScreenCorner *const room = ask<ScreenCorner *>(held, OPENED, 0u, MANY, 0u);
    for (uint32_t i = 0; i < MANY; i++) room[i] = corners[i];
    ask(held, CLOSED);
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE_MADE)(HOW, held, 0, ALL_IN_ORDER, 0, 0, 0, 0, 0, 0);
    ask(screen, LOOKS, at(NO_PICTURE), at(NO_SHADE));
    ask(screen, DRAWS, shape);
    if (!--in<uint16_t>(held, 4)) ask(held, 0, 1u);
    if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
}
void __fastcall line_drawn(void *screen, const ScreenPoint *from, const ScreenPoint *to, uint32_t colour, uint32_t colour_to) {
    g_repeats_zzzzzzzzzq++;
    drawn_flat<2, 1>(screen, {{from->x, from->y, 0, ONE, colour}, {to->x, to->y, 0, ONE, colour_to}});
}
void __fastcall triangle_drawn(void *screen, const ScreenPoint *one, const ScreenPoint *two, const ScreenPoint *three, uint32_t colour) {
    g_repeats_zzzzzzzzzq++;
    drawn_flat<3, 3>(screen, {{one->x, one->y, 0, ONE, colour}, {two->x, two->y, 0, ONE, colour}, {three->x, three->y, 0, ONE, colour}});
}

// ---- 0x489c50 ----
// What a ray meets first in a tree of squares, each with four in it.
struct InTree { uint32_t where[3], until[3]; void *its; uint32_t is_there; };
struct TreeSquare { uint32_t flags, unknown[3]; int32_t many; uint32_t unknown_two; InTree *all; };
struct SquareTree { uint32_t unknown[2]; TreeSquare *squares; };
struct Ray { uint32_t from[4], way[4]; };
struct RaySought { uint32_t unknown[2]; uint8_t *ray; };
template <class Meets> void met_in_tree(SquareTree *tree, int32_t which, Meets meets) {
    const TreeSquare &square = tree->squares[which];
    for (int32_t i = 0; i < square.many; i++)
        if (square.all[i].is_there) meets(square.all[i]);
    if (square.flags & 0xf)
        for (int32_t i = 0; i < 4; i++)
            if (square.flags & 1u << i) met_in_tree(tree, which * 4 + 1 + i, meets);
}
void __thiscall body_met_in_tree(SquareTree *self, int32_t which, const RaySought *sought) {
    g_repeats_zzzzzzzzzq++;
    enum Sought : uint32_t { WAY = 0x10, COUNTS = 0x20, KINDS = 0x28, FOUND = 0x30, NEAREST = 0x34, ITS_KINDS = 0x18, WHOSE = 8, MEETS = 4 };
    met_in_tree(self, which, [sought](InTree &its) {
        uint8_t *const ray = sought->ray;
        const auto is_other = [&](uint32_t k) { return (in(its.its, ITS_KINDS + k) ^ in(ray, KINDS + k)) & in(ray, COUNTS + k); };
        if (is_other(0) | is_other(4)) return;
        float far_off;
        if (!ask<uint8_t>(its.its, MEETS, its.where, its.until, ray, ray + WAY, &far_off) || !(far_off < in<float>(ray, NEAREST))) return;
        in(ray, FOUND) = in(its.its, WHOSE);
        in<float>(ray, NEAREST) = far_off;
    });
}
void __thiscall guest_met_in_tree(SquareTree *self, int32_t which, const RaySought *sought) {
    g_repeats_zzzzzzzzzq++;
    enum Sought : uint32_t { WAY = 0x10, KINDS = 0x20, FOUND = 0x24, NEAREST = 0x28, ITS_KIND = 0x2ac, IS_MET = 0x7c24b0 };
    met_in_tree(self, which, [sought](InTree &its) {
        uint8_t *const ray = sought->ray;
        if (!(in(ray, KINDS) & in(its.its, ITS_KIND))) return;
        float far_off;
        if (!tell<uint8_t>(IS_MET, its.its, ray, ray + WAY, &far_off)) return;
        if (in(ray, FOUND) && !(far_off < in<float>(ray, NEAREST))) return;
        in<void *>(ray, FOUND) = its.its;
        in<float>(ray, NEAREST) = far_off;
    });
}

// ---- 0x8ddda0 ----
// A corner of the land put as high as the one it touches in the square across from it, and how much it was moved added up.
template <int32_t ACROSS_BY, int32_t ALONG_BY, uint32_t CORNER> void __thiscall corner_levelled(uint8_t *self, int32_t column, int32_t row) {
    g_repeats_zzzzzzzzzq++;
    enum : uint32_t { MAY_BE = 0x8dce20, IS_CHANGED = 0x8dcde0, MOVED = 0x68, SQUARES = 0x24, TOUCHES = 3 - CORNER, OTHERS = 5, OTHERS_ROOM = 0x10f0aa4, OTHERS_MADE = 0x41cd80 };
    uint8_t *const grid = grid_known();
    if (ACROSS_BY > 0 ? column >= grid[ACROSS] - 1 : column <= 0) return;
    if (ALONG_BY > 0 ? row >= grid[ALONG] - 1 : row <= 0) return;
    typedef float Square[6];
    const float level = in<Square *>(grid, SQUARES)[(uint8_t)row * grid[ACROSS] + (uint8_t)column][CORNER];
    column += ACROSS_BY, row += ALONG_BY;
    Square &its = in<Square *>(grid, SQUARES)[(uint8_t)row * grid[ACROSS] + column];
    if (!tell<uint8_t>(MAY_BE, self, column, row, CORNER, level, ~0u, -1.0f)) return;
    tell(IS_CHANGED, self, column, row);
    Exact moved = (Exact)in<Square *>(grid, SQUARES)[(uint8_t)row * grid[ACROSS] + (uint8_t)column][TOUCHES] - level;
    if (moved < 0) moved = -moved;
    in<float>(self, MOVED) = kept(moved + in<float>(self, MOVED));
    uint32_t &others = in(&its, OTHERS * 4);
    if (!others) others = tell(OTHERS_MADE, (void *)OTHERS_ROOM, &its);
    its[TOUCHES] = level;
}

// ---- 0x9a00a0 ----
// Two windows made with a number and a shared text of their own.
template <uint32_t TABLE, uint32_t TABLE_TWO, uint32_t TABLE_THREE, uint32_t NUMBER, uint32_t TEXT> uint8_t *__thiscall window_named(uint8_t *self, uint32_t, uint32_t, uint32_t number, const Block *text) {
    g_repeats_zzzzzzzzzq++;
    enum At : uint32_t { NONE = 0xd4, IS_ON = 0xd8, PART = 0xdc, NONE_TOO = 0xe0 };
    enum : uint32_t { TITLED = 0x41c740, SCOPE = 0x1305cc4, MADE = 0x6af7e0 };
    {
        Text title(nullptr);
        Text *const its = tell<Text *>(TITLED, &title, at(SCOPE));
        tell(MADE, self, at(SCOPE), its);
    }
    in(self, NONE) = 0, self[IS_ON] = 0, in(self, NONE_TOO) = 0;
    in(self, 0) = TABLE, in(self, 4) = TABLE_TWO, in(self, PART) = TABLE_THREE;
    in(self, NUMBER) = number;
    in<Block>(self, TEXT) = *text, (*text)->holders++;
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7b2560[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x8b, 0x5d, 0x08, 0x56};
REWRITE("RepeatsZZZZZZZZZQ::LookedAt", 0x7b2560, first_0x7b2560, (&looked_at), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x7b3690[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x8a, 0x45, 0x14, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZZZZQ::LookedAtWithin", 0x7b3690, first_0x7b3690, (&looked_at_within), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x58be60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x58, 0x56, 0x57, 0x8b, 0xf9, 0x8b};
REWRITE("RepeatsZZZZZZZZZQ::TrackBeginsAt", 0x58be60, first_0x58be60, (&track_end_place<false>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x58bfd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x58, 0x56, 0x57, 0x8b, 0xf9, 0x8b};
REWRITE("RepeatsZZZZZZZZZQ::TrackEndsAt", 0x58bfd0, first_0x58bfd0, (&track_end_place<true>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x58af90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x8b, 0x45, 0x0c, 0x56, 0x50};
REWRITE("RepeatsZZZZZZZZZQ::LineBeginsWay", 0x58af90, first_0x58af90, (&line_end_way<false>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x58b0a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x8b, 0x45, 0x0c, 0x56, 0x50};
REWRITE("RepeatsZZZZZZZZZQ::LineEndsWay", 0x58b0a0, first_0x58b0a0, (&line_end_way<true>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0xcb1d50[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x8b, 0x06, 0xc7, 0x44, 0x24};
REWRITE("RepeatsZZZZZZZZZQ::ShaderPutTogether", 0xcb1d50, first_0xcb1d50, (&shader_put_together), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0xcb27c0[] = {0x83, 0xec, 0x10, 0x8b, 0x44, 0x24, 0x14, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x24, 0x89};
REWRITE("RepeatsZZZZZZZZZQ::ShaderMade", 0xcb27c0, first_0xcb27c0, (&shader_made), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x88dc60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x8b, 0x5d, 0x08, 0x56};
REWRITE("RepeatsZZZZZZZZZQ::IsOtherwiseInWater", 0x88dc60, first_0x88dc60, (&is_otherwise_in_water), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x89edd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0x75, 0x08};
REWRITE("RepeatsZZZZZZZZZQ::DrawnInWater", 0x89edd0, first_0x89edd0, (&drawn_in_water), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0xbf8a50[] = {0x53, 0x56, 0x57, 0x8b, 0xda, 0x8b, 0xf9, 0x6a, 0x03, 0xba, 0x02, 0x02, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZQ::LineDrawn", 0xbf8a50, first_0xbf8a50, (&line_drawn), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0xbf8e00[] = {0x53, 0x56, 0x57, 0x8b, 0xda, 0x8b, 0xf9, 0x6a, 0x03, 0xba, 0x02, 0x02, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZQ::TriangleDrawn", 0xbf8e00, first_0xbf8e00, (&triangle_drawn), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x489c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x8b, 0x51, 0x08, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZQ::BodyMetInTree", 0x489c50, first_0x489c50, (&body_met_in_tree), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x7b5780[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x8b, 0x51, 0x08, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZQ::GuestMetInTree", 0x7b5780, first_0x7b5780, (&guest_met_in_tree), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x8ddda0[] = {0x51, 0x53, 0x56, 0x57, 0x89, 0x4c, 0x24, 0x0c, 0xe8, 0xe3, 0xc2, 0xb2, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZZZZQ::CornerLevelledOne", 0x8ddda0, first_0x8ddda0, (&corner_levelled<1, -1, 1>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x8de100[] = {0x51, 0x53, 0x56, 0x57, 0x89, 0x4c, 0x24, 0x0c, 0xe8, 0x83, 0xbf, 0xb2, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZZZZQ::CornerLevelledTwo", 0x8de100, first_0x8de100, (&corner_levelled<1, 1, 3>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x8dd9f0[] = {0x51, 0x53, 0x56, 0x89, 0x4c, 0x24, 0x08, 0xe8, 0x94, 0xc6, 0xb2, 0xff, 0x8b, 0xf0};
REWRITE("RepeatsZZZZZZZZZQ::CornerLevelledThree", 0x8dd9f0, first_0x8dd9f0, (&corner_levelled<-1, 1, 2>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x8de000[] = {0x51, 0x53, 0x56, 0x89, 0x4c, 0x24, 0x08, 0xe8, 0x84, 0xc0, 0xb2, 0xff, 0x8b, 0xf0};
REWRITE("RepeatsZZZZZZZZZQ::CornerLevelledFour", 0x8de000, first_0x8de000, (&corner_levelled<-1, -1, 0>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x9a00a0[] = {0x6a, 0xff, 0x68, 0x81, 0xfb, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZQ::WindowNamed", 0x9a00a0, first_0x9a00a0, (&window_named<0xf81808, 0xf817f0, 0xf817dc, 0xe8, 0xec>), &g_repeats_zzzzzzzzzq);
static const uint8_t first_0x9a02f0[] = {0x6a, 0xff, 0x68, 0x01, 0xfc, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZQ::WindowNamedToo", 0x9a02f0, first_0x9a02f0, (&window_named<0xf81928, 0xf81910, 0xf818fc, 0xec, 0xe8>), &g_repeats_zzzzzzzzzq);
