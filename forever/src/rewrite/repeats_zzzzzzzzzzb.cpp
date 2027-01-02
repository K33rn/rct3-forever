// More of the larger ones: a pool tile's outline and its ways on, what looks alike drawn together, the line around points, a side divided by the water's
// levels, a line drawn, land that may be built on, rectangles taken out, things put into one shape, a sound played by its script, squares on the ground.
#include "card_buffers.h"
#include "made_and_ended.h"
#include "near_squares.h"
#include "pool_places.h"

namespace {
volatile long g_repeats_zzzzzzzzzzb;
struct Mark { float x, y, z; };

// ---- 0xab16c0 ----
// The outline of a pool's tile: of each of the pieces it is cut by, its own line turned to where it is, between them the tile's corners.
enum TileSide : int32_t { ALL_SIDES = 0xc0, NEXT_SIDE = 0x40, NO_SIDE = -1 };
struct LinePoint { float x, y, z; uint32_t unknown[6]; };
struct PieceLine { int32_t many; LinePoint *all; };
struct TilePiece { uint32_t quarters, shape, size; };
TilePiece piece_of_tile(uint32_t how) {   // (the game's own function takes these in registers of its own choice)
    TilePiece its;
    uint32_t function = 0xaad2f0;
    __asm__ volatile("pushl $1\n\tcall *%%ecx" : "+c"(function) : "a"(&its.shape), "d"(&its.quarters), "D"(&its.size), "S"(how) : "ebx", "memory", "cc");
    return its;
}
// where the side is left again, by how much of the tile the piece is
int32_t side_after(uint32_t how, int32_t side) {
    enum Cut : uint32_t { A_QUARTER = 1, A_HALF = 2, THREE_QUARTERS = 3, THREE_QUARTERS_TOO = 4, ALL_AROUND = 5, BY_ITSELF = 6 };
    const int32_t own = (int32_t)(how & ALL_SIDES);
    switch (how & 7) {
    case A_QUARTER: return (own + NEXT_SIDE) & ALL_SIDES;
    case A_HALF: return (own + NEXT_SIDE * 2) & ALL_SIDES;
    case THREE_QUARTERS:
    case THREE_QUARTERS_TOO: return (own + NEXT_SIDE * 3) & ALL_SIDES;
    case ALL_AROUND: return own;
    case BY_ITSELF: return NO_SIDE;
    }
    return side;
}
void __thiscall tile_outlined(uint8_t *self, void *outline) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { KIND = 0x120, IS_NONE = 0x20c, PIECES = 0x118, MANY_PIECES = 4, LOOKS = 0x17c, LOOKS_ID = 0x13ce3f8, SHAPES = 0xc0, POINT_ADDED = 0xa90b00, LINE_OF = 0xbca8f0, CODE = 0xbca360, TURN = 0xbca7e0, TURNED = 0x85cb30 };
    if (in(self, KIND) || self[IS_NONE]) return;
    const auto point = [outline](float x, float z, uint32_t is_joined) { tell(POINT_ADDED, outline, x, z, is_joined); };
    const auto corner = [&](int32_t side) { point(side == 0 || side == NEXT_SIDE * 3 ? -2.0f : 2.0f, side < NEXT_SIDE * 2 ? 2.0f : -2.0f, 0); };
    const auto corners = [&](int32_t from, int32_t to) {
        for (; from != to; from = (from + NEXT_SIDE) & ALL_SIDES) corner(from);
        return to;
    };
    const uint8_t *const pieces = self + PIECES;
    if (!in(self, PIECES)) {
        for (int32_t side = 0; side <= ALL_SIDES; side += NEXT_SIDE) corner(side);
        return;
    }
    int32_t first = NO_SIDE, side = NO_SIDE;
    for (uint32_t k = 0; k < MANY_PIECES && pieces[k]; k++) {
        const uint32_t how = pieces[k];
        const TilePiece piece = piece_of_tile(how);
        const PieceLine *const line = tell<const PieceLine *>(LINE_OF, in<void *>(other<LOOKS_ID>(self, LOOKS), SHAPES), piece.shape, piece.size);
        if (!line) continue;
        const int32_t own = (int32_t)(how & ALL_SIDES);
        if (side >= 0) corners(side, own);
        else first = own;
        side = side_after(how, side);
        const bool is_by_itself = (how & 7) == 6;
        alignas(16) float turn[4][4];
        const uint32_t code = ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t))CODE)(piece.shape, 0, piece.size);
        ((void(__fastcall *)(float (*)[4], uint32_t))TURNED)(turn, ((uint32_t(__fastcall *)(uint32_t, uint32_t))TURN)(code, piece.quarters));
        for (int32_t i = line->many - 1; i >= 0; i--) {
            const LinePoint &its = line->all[i];
            const auto turned = [&](uint32_t axis, bool is_rounded) -> Exact {
                const Exact along = (Exact)its.x * turn[0][axis], up = (Exact)its.y * turn[1][axis], across = kept((Exact)its.z * turn[2][axis]);
                return (is_rounded ? kept(along + kept(up)) : kept(along) + up) + across;
            };
            point(kept(turned(0, true)), kept(turned(2, false)), i || is_by_itself);
        }
    }
    if (side >= 0 && first >= 0) corners(side, first);
}

// ---- 0xaba730 ----
// Where one may get to from a place in a pool: to each of the nine around it, within the tile, in the tile beside it or to its other level.
constexpr uint32_t STEP_WAYS = 0xf930c0;   // (nine for each of the nine places of a tile)
void __thiscall ways_on(uint8_t *self, void *looked, const Where *from) {
    g_repeats_zzzzzzzzzzb++;
    enum At : uint32_t { IS_OLD = 0xe8, INSIDE = 0xe9, LEVELS = 0xfd, AROUND = 0x108, AROUND_MANY = 0x10c, IS_COVERED = 0x110, KIND = 0x120, SLOPE = 0x124, LEVEL = 0x134 };
    enum : uint32_t { MADE_NEW = 0xab6050, AROUND_FOUND = 0xab8210, TABLE = 0xf72040, REFERS_AS = 0x7cbf50, REFERS_TO = 0xa7ca50, REACHED = 0xaab930, PLACE_AS = 0x7cd120 };
    enum : uint32_t { PLACES = 9, MIDDLE = 4, INSIDE_IT = 4, IS_STAIRS = 2, TURNS_TOO = 0x200, SHUT = 0xc0, ALL_TURNS = 20, UNDER_COVER = 0x80, TO_COVER = 0x40, OF_LADDER = 6, GOES_IN = 8, GOES_DOWN = 9 };
    enum : int32_t { NOT_THERE = -1, DEEPER = -2 };
    const auto up_to_date = [](uint8_t *tile) { if (tile[IS_OLD]) of(MADE_NEW, tile); };
    up_to_date(self);
    if (!in(self, AROUND_MANY)) of(AROUND_FOUND, self);
    for (uint32_t k = 0; k < PLACES; k++) {
        Where to;
        float cost = 1;
        uint32_t way;
        const bool is_upper = from->is_shallow & 1;
        if (k == MIDDLE) {   // (to the same place of the stairs' other end)
            if (in(self, KIND) != IS_STAIRS || from->side != MIDDLE) continue;
            to.is_shallow = !is_upper, to.side = MIDDLE;
            kept_anew((uint8_t *)to.reference, TABLE, self, REFERS_AS);
            cost = kept((Exact)in<int32_t>(self, SLOPE) * 1.0f);
            way = OF_LADDER | is_upper;
        } else {
            const uint32_t how = ((const uint16_t *)STEP_WAYS)[from->side * PLACES + k];
            uint32_t side = how & 0xf;
            if (side == INSIDE_IT) {
                uint32_t which = how >> 4 & 0x1f;
                if (is_upper)
                    if (const uint32_t times = (in(self, SLOPE) + 1) & 3) which = (which + ALL_TURNS - times * 5) % ALL_TURNS;
                way = self[INSIDE + which];
                if ((way & SHUT) == SHUT) continue;
                if (how & TURNS_TOO) {   // (the other way around)
                    uint32_t its = way & 0x3f;
                    if (its < 8) its ^= 1;
                    way = its | (way & 0x80) >> 1 | (way & 0x40) << 1;
                }
                to.is_shallow = is_upper;
                kept_anew((uint8_t *)to.reference, TABLE, self, REFERS_AS);
                const uint8_t place = (uint8_t)(from->side + k - MIDDLE);
                to.side = place > 8 ? (uint8_t)(place - PLACES) : place;
            } else {
                int32_t goes = in<int8_t>(self, LEVELS + from->side);
                if (is_upper) goes = in<int32_t>(self, SLOPE), side += PLACES;
                uint8_t *const beside = reference(in<void *>(self, AROUND), side * sizeof(Reference)).its<POOL_TILE>();
                if (!beside) continue;
                up_to_date(beside);
                const uint32_t place = how >> 4;
                const int32_t theirs = in<int8_t>(beside, LEVELS + place), here = in<int32_t>(self, LEVEL) + goes, there = in<int32_t>(beside, LEVEL);
                if (theirs == NOT_THERE) continue;
                if (here != there + theirs && !(in(beside, KIND) == IS_STAIRS && here == there + in<int32_t>(beside, SLOPE))) continue;
                if (goes == DEEPER) way = GOES_DOWN;
                else if (goes < 0) continue;
                else way = GOES_IN;
                to.is_shallow = 0, to.side = (uint8_t)place;
                uint32_t its[7];
                tell(REFERS_TO, its, beside);
                tell(REFERS_AS, to.reference, its);
                reference_gone(its, 0);
                if (in(beside, KIND) == IS_STAIRS && in<int32_t>(beside, LEVEL) != in<int32_t>(self, LEVEL) + goes) to.is_shallow |= 1;
                up_to_date(self);
                if (self[IS_COVERED]) way |= UNDER_COVER;
                up_to_date(beside);
                if (beside[IS_COVERED]) way |= TO_COVER;
            }
        }
        struct Given { const Where *to; uint32_t way, is_apart; float cost; } given = {&to, way, !(k & 1) && k != MIDDLE, cost};
        call_in_place(REACHED, looked, 0x30, [](uint8_t *room, void *context) {
            const Given &its = *(const Given *)context;
            tell(PLACE_AS, room, its.to);
            in(room, 0x24) = its.way, in(room, 0x28) = its.is_apart, in<float>(room, 0x2c) = its.cost;
        }, &given);
    }
}

// ---- 0x5a05c0 ----
// A piece of track to be drawn: put with those that look the same, or the first of its own kind, in its place by how far it is. Not drawn: done away with.
struct TrackPlace { void *piece; uint32_t how, unknown[2]; float rows[3][4]; };
struct Wanted { uint32_t unknown[3], on_hill, in_rain, is_wet, is_dark, unknown_two, is_plain, unknown_three; };
struct DrawnKind { uint8_t unknown[0x50]; float further, nearest; };
struct DrawnKinds { int32_t more; DrawnKind **all; int32_t room, many; };
float apart(const Mark &one, const Mark &two) {   // (by the axes)
    const float x = kept((Exact)one.x - two.x);
    return kept(__builtin_fabsl((Exact)one.y - two.y) + __builtin_fabsl((Exact)one.z - two.z) + __builtin_fabsl(x));
}
uint32_t __thiscall piece_drawn(uint8_t *self, uint32_t, uint8_t *piece) {
    g_repeats_zzzzzzzzzzb++;
    enum At : uint32_t { WHOLE = 4, IS_FRONT = 0xc, KNOWN = 0x24, IN_ORDER = 0x28, LOOKER_AT = 0x30, LIGHT = 0x54, ANY_SLOPE = 0x58, WANTS = 0x9c, MODEL = 8, FRONT_MORE = 0x34, BACK_MORE = 0x3c, FRONT = 0x50, BACK = 0x90, FURTHER = 0x50 };
    enum : uint32_t { IS_SEEN = 0x5cfb10, MAY_BE = 0xbc4760, SLOPE = 0xbc54e0, STANDS = 0x5cfd40, KIND_MADE = 0x59f270, KIND_SIZE = 0x90, FOUND = 0xbe82b0, KEPT = 0xbe8230, PUT_IN = 0x59f320, NEARER = 0x5a0380, LONGER = 0x59eca0, LIT = 0x59ffa0, PIECE_ENDED = 0xbd1880 };
    enum : uint32_t { ITS_KIND = 0x10, ITS_LOOKS = 0x18, ITS_WAYS = 0x1c, ITS_LEVELS = 0xe4, ITS_OTHER = 0x170, NO_MATTER = 0x52, HAS_OTHER = 0x400000, UPSIDE_DOWN = 4 };
    const auto done_away = [piece] {
        if (!piece) return 0u;
        of(PIECE_ENDED, piece);
        destroyed(piece);
        return 0u;
    };
    if (!tell<uint8_t>(IS_SEEN, self + WHOLE + in(in<void *>(self, WHOLE), 4), piece)) return done_away();
    uint8_t *const model = in<uint8_t *>(piece, MODEL);
    const TrackPlace &from = in<TrackPlace>(piece, self[IS_FRONT] ? FRONT : BACK);
    TrackPlace place;
    place.piece = from.piece, place.how = from.how;
    for (uint32_t r = 0; r < 3; r++) for (uint32_t c = 0; c < 3; c++) in(&place.rows[r][c], 0) = in((void *)&from.rows[r][c], 0);

    const uint32_t ways = in(model, ITS_WAYS);
    const Wanted &wanted = *in<const Wanted *>(self, WANTS);
    const auto is_as = [ways](uint32_t bit, uint32_t want) { return (ways >> bit & 1) == (want == 1); };
    if (in(model, ITS_KIND) != NO_MATTER && !is_as(1, wanted.on_hill)) return done_away();
    if (!is_as(24, wanted.is_dark) || !is_as(12, wanted.is_wet) || !is_as(3, wanted.in_rain) || !of<uint8_t>(MAY_BE, in<void *>(model, ITS_KIND))) return done_away();
    if (!self[ANY_SLOPE] && of(SLOPE, &place) && of(SLOPE, &place) != UPSIDE_DOWN) return done_away();
    const bool has_other = in(model, ITS_LOOKS) & HAS_OTHER && in<int32_t>(model, ITS_LEVELS) >= 3 && in(model, ITS_OTHER);
    if (has_other != !wanted.is_plain) return done_away();

    Mark there, room;
    tell(STANDS, piece, &there, (uint32_t)!self[IS_FRONT]);
    const Mark here = *tell<const Mark *>(STANDS, piece, &room, (uint32_t)self[IS_FRONT]);
    void *const light = in<void *>(self, LIGHT);
    const float length = apart(here, there), further = light ? in<float>(light, FURTHER) : 0, distance = apart(in<Mark>(self, LOOKER_AT), here);
    void *const its_room = memory(KIND_SIZE);
    DrawnKind *const made = its_room ? tell<DrawnKind *>(KIND_MADE, its_room, &place, kept((Exact)length + further), distance, in(self, LIGHT), &here, (uint32_t)(in(piece, self[IS_FRONT] ? FRONT_MORE : BACK_MORE) != 0)) : nullptr;
    if (void *const same = tell<void *>(FOUND, in<void *>(self, KNOWN), made)) {
        tell(PUT_IN, in<void *>(self, LIGHT), same, piece, length);
        tell(NEARER, same, in(self, LIGHT), piece, length, in(self, IN_ORDER));
        deleted(made);
        return 0;
    }
    tell(KEPT, in<void *>(self, KNOWN), made, made);
    DrawnKinds &all = *in<DrawnKinds *>(self, IN_ORDER);
    ((void(__fastcall *)(DrawnKind ***, int32_t *, int32_t *, int32_t))LONGER)(&all.all, &all.room, &all.many, all.more);
    const auto far_off = [](const DrawnKind *one) { return (Exact)one->nearest + one->further; };
    int32_t at = 0;
    if (all.many > 0) {
        const float its = kept(far_off(made));
        int32_t last = all.many - 1;
        while (at < last) {
            const int32_t middle = (last + at) >> 1;
            const Exact other = far_off(all.all[middle]);
            if (other < its) at = middle + 1;
            else if (other > its) last = middle - 1;
            else {
                at = middle;
                break;
            }
        }
        if (far_off(made) > far_off(all.all[at])) at++;
        for (int32_t i = all.many; i > at; i--) all.all[i] = all.all[i - 1];
    }
    all.all[at] = made;
    all.many++;
    tell(PUT_IN, in<void *>(self, LIGHT), made, piece, length);
    tell(LIT, made, in(self, LIGHT));
    return 0;
}

// ---- 0x938030 ----
// The shortest line around points, as seen from above: all in order by the way they are from the leftmost, and those left out where it would turn in.
struct Around { uint32_t unknown[3]; int32_t many; const struct Seen { float x, y, z; uint32_t unknown; } *all; };
static_assert(sizeof(Around::Seen) == 0x10);
struct FlatSpot { float x, z; };
Exact arc_of(Exact share) {
    __asm__ volatile("call *%1" : "+t"(share) : "r"((uintptr_t)0xddebc0) : "eax", "ecx", "edx", "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return share;
}
FlatSpot *__thiscall line_around(const Around *self, int32_t *many_given) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { MOVED = 0xddf260 };
    int32_t many = self->many;
    if (!many) return *many_given = 0, nullptr;
    const auto moved = [](int32_t *to, const int32_t *from, int32_t count) { ((void *(__cdecl *)(void *, const void *, uint32_t))MOVED)(to, from, count * 4); };
    float left = __FLT_MAX__, its_z = __FLT_MAX__;
    for (int32_t i = 0; i < many; i++)
        if (left > self->all[i].x) left = self->all[i].x, its_z = self->all[i].z;

    float *const ways = (float *)room_for_many(many * 4);
    int32_t *const order = (int32_t *)room_for_many(self->many * 4);
    for (int32_t i = 0; i < self->many; i++) {
        const Exact x = (Exact)self->all[i].x - left, z = (Exact)self->all[i].z - its_z;
        const float off = kept(z);
        const Exact length = root(z * off + x * x);
        const float size = kept(length);
        float way = -1.5707964f;   // (the leftmost itself: before all others)
        if (length > at<float>(0xf2cf10)) way = kept(arc_of((Exact)off / size));
        ways[i] = way;
        int32_t k = 0;
        while (k < i && !(way < ways[order[k]])) k++;
        moved(order + k + 1, order + k, i - k);
        order[k] = i;
    }
    freed(ways);

    many = self->many;
    for (int32_t k = 2; k < many; k++)
        while (k > 1) {
            const Around::Seen &one = self->all[order[k - 2]], &two = self->all[order[k - 1]], &three = self->all[order[k]];
            const Exact x = (Exact)two.x - one.x, z = (Exact)two.z - one.z;
            if (((Exact)three.x - two.x) * z - ((Exact)three.z - two.z) * x > 0 && z * z + x * x > at<float>(0xf3312c)) break;
            moved(order + k - 1, order + k, many - k);
            k--, many--;
        }
    FlatSpot *const line = (FlatSpot *)room_for_many((many + 1) * sizeof(FlatSpot));
    for (int32_t i = 0; i <= many; i++) {   // (back to where it began)
        const Around::Seen &its = self->all[order[i < many ? i : 0]];
        in(&line[i].x, 0) = in((void *)&its.x, 0), in(&line[i].z, 0) = in((void *)&its.z, 0);
    }
    freed(order);
    *many_given = many + 1;
    return line;
}

// ---- 0x8c0680 ----
// The side of a piece of land, from its upper edge to its lower one, divided where the water's levels are: between them whole squares, at both ends
// what is left of it, a triangle where the edge goes through a level.
void __fastcall side_divided(const Mark *one, const Mark *two, const Mark *under_one, const Mark *under_two, uint32_t near_one, uint32_t near_two, uint32_t a, uint32_t b, uint32_t c, uint32_t d, void *levels_of, uint32_t e, uint32_t f, uint32_t g) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { LEVELS_FOUND = 0x8c0170, LEVELS = 0x13113b8, SQUARE = 0x8be610, TRIANGLE = 0x8be510 };
    struct Level { float to, from; };
    const auto square = [=](const Mark &p, const Mark &q, const Mark &r, const Mark &s) {
        ((void(__fastcall *)(const Mark *, const Mark *, const Mark *, const Mark *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SQUARE)(&p, &q, &r, &s, near_one, near_two, a, b, c, d, e, f, g);
    };
    const auto triangle = [=](const Mark &p, const Mark &q, const Mark &r, uint32_t middle) {   // (the middle one on one side or the other)
        ((void(__fastcall *)(const Mark *, const Mark *, const Mark *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))TRIANGLE)(&p, &q, &r, near_one, middle, near_two, a, b, c, d, e, f, g);
    };
    const auto raised_to = [](const Mark &its, float y) {
        Mark made;
        in(&made.x, 0) = in((void *)&its.x, 0), made.y = y, in(&made.z, 0) = in((void *)&its.z, 0);
        return made;
    };
    const auto no_higher = [](float y, float most) { return y > most ? most : y; };
    const int32_t many = of<int32_t>(LEVELS_FOUND, levels_of);
    {
        const float top = at<const Level *>(LEVELS)[0].from;
        const Mark low_one = raised_to(*under_one, top), low_two = raised_to(*under_two, top);
        const bool is_one = top < one->y, is_two = top < two->y;
        if (is_one && is_two) square(*one, *two, low_one, low_two);
        else if (is_one) triangle(low_one, *one, *two, near_one);
        else if (is_two) triangle(*one, *two, low_two, near_two);
    }
    for (int32_t i = 1; i < many; i++) {
        const float to = at<const Level *>(LEVELS)[i - 1].to, from = at<const Level *>(LEVELS)[i].from;
        const Mark high_one = raised_to(*one, no_higher(one->y, to)), high_two = raised_to(*two, no_higher(two->y, to));
        const Mark low_one = raised_to(*under_one, no_higher(one->y, from)), low_two = raised_to(*under_two, no_higher(two->y, from));
        square(high_one, high_two, low_one, low_two);
    }
    const float last = at<const Level *>(LEVELS)[many - 1].to;
    const Mark high_one = raised_to(*one, no_higher(one->y, last)), high_two = raised_to(*two, no_higher(two->y, last));
    const bool is_one = high_one.y > under_one->y, is_two = high_two.y > under_two->y;
    if (is_one && is_two) square(high_one, high_two, *under_one, *under_two);
    else if (is_one) triangle(*under_one, high_one, high_two, near_one);
    else if (is_two) triangle(high_one, high_two, *under_two, near_two);
}

// ---- 0xbd44d0 ----
// A line drawn on the screen from where the last one ended, as wide as it is set to: four corners, or two where it has no width.
struct LineDrawer {
    uint32_t table, unknown[0x13];
    float x, y;
    uint32_t unknown_two[6];
    float wide;
    uint32_t unknown_three[0x4d];
    uint8_t has_second, has_third, unknown_four[2];
    uint32_t colour_from, second_from, colour_to, second_to;
};
static_assert(__builtin_offsetof(LineDrawer, x) == 0x50 && __builtin_offsetof(LineDrawer, wide) == 0x70 && __builtin_offsetof(LineDrawer, has_second) == 0x1a8 && __builtin_offsetof(LineDrawer, second_to) == 0x1b8);
void __thiscall line_drawn(LineDrawer *self, float x, float y) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { SHAPE = 0xbe8fe0, ALL_THERE_IS = 0x40000000, DRAWN = 0x44, IN_A_ROW = 4, A_LINE = 1, PLAIN = 0x1005, WITH_SECOND = 0x1205, WITH_THIRD = 0x1605 };
    if (self->x == x && self->y == y) return;
    const uint32_t colours = !self->has_second ? 1 : !self->has_third ? 2 : 3, across = 0x14 + colours * 4, size = across + 8;
    const auto put = [=](uint8_t *to, Exact px, Exact py, float u, float v) {
        in<float>(to, 0) = (float)px, in<float>(to, 4) = (float)py, in<float>(to, 8) = 1;
        in<float>(to, 0xc) = 0, in<float>(to, 0x10) = 0, in<float>(to, 0x14) = -1;
        in<float>(to, across) = u, in<float>(to, across + 4) = v;
    };
    const auto coloured = [=](uint8_t *to, uint32_t colour, uint32_t second) {
        in(to, 0x18) = self->has_second ? second : colour;
        if (colours == 3) in(to, 0x1c) = second;
    };
    const bool is_wide = self->wide > 0;
    const uint32_t many = is_wide ? 4 : 2;
    void *const corners = card_vertices(many, colours == 1 ? PLAIN : colours == 2 ? WITH_SECOND : WITH_THIRD);
    uint8_t *const all = card_opened<uint8_t>(corners, many);
    if (is_wide) {
        const Exact on_y = (Exact)y - self->y, on_x = (Exact)self->x - x;
        const Exact by = (Exact)self->wide * 0.5f / root(on_y * on_y + on_x * on_x);
        const float side_x = kept(by * on_y), side_y = kept(on_x * by);
        put(all, (Exact)side_x + self->x, (Exact)side_y + self->y, 0, 0);
        put(all + size, (Exact)self->x - side_x, (Exact)self->y - side_y, 0, 1);
        self->x = x, self->y = y;
        put(all + size * 3, (Exact)self->x - side_x, (Exact)self->y - side_y, 1, 1);
        put(all + size * 2, (Exact)side_x + self->x, (Exact)side_y + self->y, 1, 0);
        for (uint32_t i = 0; i < 4; i++) coloured(all + size * i, i < 2 ? self->colour_from : self->colour_to, i < 2 ? self->second_from : self->second_to);
    } else {
        put(all, self->x, self->y, 0, 0);
        self->x = x, self->y = y;
        put(all + size, self->x, self->y, 1, 0);
        for (uint32_t i = 0; i < 2; i++) coloured(all + size * i, self->colour_from, self->second_from);
    }
    card_closed(corners);
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE)(is_wide ? IN_A_ROW : A_LINE, corners, nullptr, ALL_THERE_IS, 0, 0, 0, 0, 0, 0);
    card_dropped(corners);
    ask(self, DRAWN, shape);
    if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
}

// ---- 0x847870 ----
// Whether the land where something would stand may be made lower for it: how low and how high it is on each square asked of it, what stands out put down.
struct LandCell {
    float heights[4];
    uint32_t unknown;
    const float *old;   // (as they were before, while it is being changed)
    float height(uint32_t k) const { return old ? old[k] : heights[k]; }
};
static_assert(sizeof(LandCell) == 0x18);
struct Lowest { float low, high; };
Lowest lowest_of(const LandCell &cell) {
    Lowest its = {cell.heights[0], cell.heights[0]};
    for (uint32_t k = 1; k < 4; k++) {
        if (its.low > cell.heights[k]) its.low = cell.heights[k];
        if (its.high < cell.heights[k]) its.high = cell.heights[k];
    }
    return its;
}
uint8_t __fastcall land_allows(void *self) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { MAY_CHANGE_LAND = 0x10edc68, NEEDS_NONE = 0x44, SQUARES = 0x1c, HEIGHTS = 0x20, BEGUN = 0x843900, TILES = 0x13ce668, IS_TRIED = 0x1079, CELLS = 0x24, MAY_CHANGE = 0x8fb1f0, WATERS = 0x436770, WATER_AT = 0x93dbf0 };
    if (!at(MAY_CHANGE_LAND) || ask(self, NEEDS_NONE)) return true;
    const uint8_t *const land = grid_known();
    const auto cell_at = [land](int32_t x, int32_t z) -> const LandCell * {
        if (x < 0 || z < 0 || x >= land[ACROSS] || z >= land[ALONG]) return nullptr;
        return in<const LandCell *>((void *)land, CELLS) + (uint8_t)z * land[ACROSS] + x;
    };
    struct { int32_t left, front, right, back; } squares;
    of(BEGUN, &squares);
    ask(self, SQUARES, &squares);
    float low, high, all_low = 1e8f, all_high = -1e8f;
    for (int32_t z = squares.front; z <= squares.back; z++)
        for (int32_t x = squares.left; x <= squares.right; x++) {
            if (!ask<uint8_t>(self, HEIGHTS, x, z, &low, &high)) continue;
            const LandCell *const cell = cell_at(x, z);
            if (!cell) continue;
            if ((Exact)low + at<float>(0xf283d8) < lowest_of(*cell).low) low = kept((Exact)low - 0.5f);
            if (low < all_low) all_low = low;
            if (high > all_high) all_high = high;
        }
    if (all_low > all_high) return true;
    enum : int32_t { MOST = 1000 };
    const auto lesser = [](int32_t a, int32_t b) { return a < b ? a : b; };
    const auto greater = [](int32_t a, int32_t b) { return a > b ? a : b; };
    const int32_t left = lesser(MOST, squares.left), front = lesser(MOST, squares.front), right = greater(-MOST, squares.right), back = greater(-MOST, squares.back);
    for (int32_t z = front; z <= back; z++)
        for (int32_t x = left; x <= right; x++) {
            const LandCell *const cell = cell_at(x, z);
            if (!cell) continue;
            const Lowest its = lowest_of(*cell);
            if (its.low >= (Exact)all_high + 2.0f || (Exact)all_low + 0.5f >= its.high) continue;
            float was[4], lowered[4];
            bool is_changed = false;
            for (uint32_t k = 0; k < 4; k++) {
                was[k] = cell->height(k);
                const float height = cell->height(k);
                lowered[k] = height > all_low ? all_low : height;
                is_changed |= lowered[k] != was[k];
            }
            if (!is_changed) continue;
            uint8_t &is_tried = in<uint8_t>(at<void *>(TILES), IS_TRIED);
            is_tried = 1;
            const uint8_t may = ((uint8_t(__fastcall *)(uint32_t, uint32_t, const float *, const float *))MAY_CHANGE)((uint8_t)x, (uint8_t)z, was, lowered);
            in<uint8_t>(at<void *>(TILES), IS_TRIED) = 0;
            uint32_t level;
            uint8_t both;
            if (tell(WATER_AT, called<void *>(WATERS), x, z, &level, &both) || !may) return false;
        }
    return true;
}

// ---- 0x812110 ----
// A rectangle taken out of those that make up a shadow: the others move up, what it covered by itself is taken from the area that counts, and where the
// outermost went with it all of it is to be put together again.
struct Covered { float left, front, right, back; uint32_t unknown; uint32_t mesh, part; };
struct ShadowStore { struct Mesh { uint32_t unknown[2]; struct Part { uint32_t unknown[2]; int32_t which; } *parts; uint32_t unknown_two; } *meshes; };
struct ListedIn { void **all; int32_t room, many; };
struct Shadow {
    uint32_t unknown[2];
    float left, front, right, back;
    uint32_t unknown_two[4];
    void *put_by, *put;
    uint8_t is_to_do, is_changed, unknown_three[2];
    float area, covers, share;
    Covered *all;
    int32_t *order, many;
};
static_assert(sizeof(Covered) == 0x1c && __builtin_offsetof(Shadow, put_by) == 0x28 && __builtin_offsetof(Shadow, area) == 0x34 && __builtin_offsetof(Shadow, many) == 0x48);
void listed_in(uint8_t *store, uint32_t offset, void *its) {
    enum : uint32_t { LONGER = 0x80ebb0 };
    ListedIn &list = in<ListedIn>(store, offset);
    if (list.many >= list.room) tell(LONGER, &list, list.many > 0 ? list.many * 2 : 32);
    list.all[list.many] = its;
    list.many++;
}
void __thiscall rectangle_gone(Shadow *self, int32_t mesh, int32_t part) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { STORE = 0x436030, BY_ITSELF = 0x80ff10, AS = 0xbe7450, LET_GO = 0x80f610, CHANGED = 0x8c, TO_DO = 0x5c };
    const auto store = [] { return called<uint8_t *>(STORE); };
    const auto number = [&](uint32_t m, uint32_t p) -> int32_t & { return in<ShadowStore>(store(), 0).meshes[m].parts[p].which; };
    const int32_t which = number(mesh, part);
    int32_t place = 0;
    while (place < self->many && self->order[place] != which) place++;
    const float alone = kept(tell<Exact>(BY_ITSELF, self, which, place));

    float left = 1e10f, front = 1e10f, right = -1e10f, back = -1e10f;
    const auto within = [&](const Covered &one) {
        if (left > one.left) left = one.left;
        if (one.right > right) right = one.right;
        if (one.front < front) front = one.front;
        if (one.back > back) back = one.back;
    };
    for (int32_t i = 0; i < which; i++) within(self->all[i]);
    for (int32_t i = which; i < self->many - 1; i++) {
        Covered &to = self->all[i];
        const Covered &next = self->all[i + 1];
        tell(AS, &to, &next);
        to.unknown = next.unknown, to.mesh = next.mesh, to.part = next.part;
        number(self->all[i].mesh, self->all[i].part) = i;
        within(self->all[i]);
    }
    for (int32_t i = 0; i < self->many - (place < self->many); i++) {
        if (i >= place) self->order[i] = self->order[i + 1];
        if (self->order[i] > which) self->order[i]--;
    }
    const Exact area = ((Exact)right - left) * ((Exact)back - front);
    self->area = (float)area;
    if (!--self->many) {
        self->area = self->covers = self->share = 0;
        return;
    }
    self->covers = kept(self->many == 1 ? area : (Exact)self->covers - alone);
    self->share = (float)(self->covers / area);
    if (left > self->left || right < self->right || front > self->front || back < self->back) {
        if (self->put_by && self->put) tell(LET_GO, self->put_by, self->put);
        self->put_by = self->put = nullptr;
        if (self->is_to_do) return;
        listed_in(store(), TO_DO, self);
        self->is_to_do = 1;
    } else if (!self->is_changed) {
        listed_in(store(), CHANGED, self);
        self->is_changed = 1;
    }
}

// ---- 0x978970 ----
// Things that look alike put into one shape: every corner where its own thing has it, each thing as faint as it is, and the triangles of how fine it is
// drawn; from the third on they are turned inside out.
struct MeshCorner { float x, y, z, nx, ny, nz; uint32_t colour, u, v; };
struct ThingMesh { uint8_t unknown[0x18]; int32_t corners_many, numbers_many; const MeshCorner *corners; const int32_t *numbers; };
struct ThingDrawn { uint8_t unknown[0x20]; float rows[4][4]; uint8_t unknown_two[0xc]; const ThingMesh *mesh; uint8_t unknown_three[0x1c]; float shows; uint8_t unknown_four[0x10]; int32_t how_fine; };
static_assert(__builtin_offsetof(ThingDrawn, mesh) == 0x6c && __builtin_offsetof(ThingDrawn, shows) == 0x8c && __builtin_offsetof(ThingDrawn, how_fine) == 0xa0);
uint32_t faintness(float shows) {   // (never all of it)
    enum : uint32_t { MOST = 0xfe };
    if (shows <= 0) return 0;
    return shows >= 1 ? MOST : (uint32_t)whole((Exact)shows * 254.0f);
}
void __thiscall put_together(const uint8_t *self, const ThingDrawn *const *all, int32_t many) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { CORNERS = 0x58, NUMBERS = 0x5c, WHITE = 0xffffff, DRAWN_IN = 0x1408b88, TURNED_FROM = 3 };
    const uint32_t corners_many = in((void *)self, CORNERS), numbers_many = in((void *)self, NUMBERS);
    void *const corners = card_vertices(corners_many);
    MeshCorner *const corners_all = card_opened<MeshCorner>(corners, corners_many);
    if (MeshCorner *to = corners_all) {
        for (int32_t t = 0; t < many; t++) {
            const ThingDrawn &thing = *all[t];
            const auto &rows = thing.rows;
            const uint32_t colour = faintness(thing.shows) << 24 | WHITE;
            for (int32_t i = 0; i < thing.mesh->corners_many; i++, to++) {
                const MeshCorner &its = thing.mesh->corners[i];
                const auto placed = [&](uint32_t a) { return kept((Exact)its.z * rows[2][a] + (Exact)its.y * rows[1][a] + (Exact)its.x * rows[0][a] + rows[3][a]); };
                const float x = placed(0), y = placed(1), z = placed(2);
                const Exact none = 0;
                const Exact nx = (Exact)its.ny * rows[1][0] + (Exact)its.nx * rows[0][0] + (Exact)its.nz * rows[2][0] + rows[3][0] * none;
                const Exact ny = (Exact)its.nx * rows[0][1] + (Exact)its.ny * rows[1][1] + (Exact)its.nz * rows[2][1] + rows[3][1] * none;
                const Exact nz = (Exact)its.nz * rows[2][2] + (Exact)its.nx * rows[0][2] + (Exact)its.ny * rows[1][2] + rows[3][2] * none;
                to->x = x, to->y = y, to->z = z, to->nx = (float)nx, to->ny = (float)ny, to->nz = (float)nz;
                to->colour = colour, to->u = its.u, to->v = its.v;
            }
        }
        card_closed(corners);
    }
    void *const numbers = card_numbers(numbers_many);
    uint16_t *const numbers_all = card_opened<uint16_t>(numbers, numbers_many);
    if (uint16_t *to = numbers_all) {
        int32_t first = 0;
        for (int32_t t = 0; t < many; t++) {
            const ThingMesh &mesh = *all[t]->mesh;
            const int32_t fine = all[t]->how_fine, count = mesh.numbers_many;
            if (fine >= (int32_t)TURNED_FROM) {   // (the last triangle first)
                const int32_t *from = mesh.numbers + count * (fine - (int32_t)TURNED_FROM) + count - 3;
                for (int32_t i = 0; i < count / 3; i++, from -= 3)
                    for (uint32_t k = 0; k < 3; k++) *to++ = (uint16_t)(from[k] + first);
            } else
                for (int32_t i = 0; i < count; i++) *to++ = (uint16_t)(mesh.numbers[count * fine + i] + first);
            first += mesh.corners_many;
        }
        card_closed(numbers);
    }
    if (corners_all && numbers_all) card_shown(corners, numbers, numbers_many, DRAWN_IN);
    card_dropped(corners);
    card_dropped(numbers);
}

// ---- 0x82e8f0 ----
// A sound played by its script as time goes on: one of several begun or ended at its times, how loud it is and how high going over to what is set next.
struct Playing {   // (as its list has it: its own links first)
    Playing *next, *before, *its;
    uint32_t unknown[3];
    uint8_t *player;
    uint8_t is_begun, is_going, is_alone, unknown_two;
    float loud;
    uint32_t group, unknown_three[2];
    float pitch, usual_pitch;
    uint32_t unknown_four;
    float played, length;
    uint32_t unknown_five[2];
    float lasts;
};
static_assert(__builtin_offsetof(Playing, player) == 0x18 && __builtin_offsetof(Playing, group) == 0x24 && __builtin_offsetof(Playing, pitch) == 0x30 && __builtin_offsetof(Playing, length) == 0x40 && __builtin_offsetof(Playing, lasts) == 0x4c);
struct SoundSet { int32_t many; void *const *all; };
struct HeardFrom { float near_by, far_off; uint32_t unknown; };
struct Scripted {
    const SoundSet *sounds;
    const HeardFrom *heard;
    uint32_t how;
    float time, loud, loud_next, loud_when, pitch, pitch_next, pitch_when;
    Playing *first;
    uint32_t unknown[3];
    Playing *last;
    uint32_t unknown_two;
    const float *script;
};
static_assert(__builtin_offsetof(Scripted, first) == 0x28 && __builtin_offsetof(Scripted, last) == 0x38 && __builtin_offsetof(Scripted, script) == 0x40);
void louder(Playing *its, float loud) {
    enum : uint32_t { IS_QUIET = 0x12f0168, LOUDNESS = 0x10edd40, LOUD = 0x58 };
    its->loud = loud;
    in<float>(its->player, LOUD) = at<uint32_t[]>(IS_QUIET)[its->group] ? 0 : (float)((Exact)loud * at<float[]>(LOUDNESS)[its->group]);
}
void higher(Playing *its, float pitch) {
    enum : uint32_t { PITCH = 0x5c };
    its->pitch = pitch;
    in<float>(its->player, PITCH) = (float)((Exact)pitch * its->usual_pitch);
    its->played = 0;
    its->lasts = (float)((Exact)its->length / pitch);
}
void __thiscall script_played(Scripted *self, float by, void *whose) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { SOUND_ENDED = 0x47cba0, STOPPED = 0x82a6e0, SOUND_MADE = 0x82a3d0, SOUND_SIZE = 0x70, BEGUN = 0xce4770, NEAR_BY = 0x10f079c, FAR_OFF = 0x10f07a0, PLAYER_WHERE = 0x50 };
    enum : uint32_t { ONE_AT_A_TIME = 1, IS_SILENT = 2 };
    enum Does : uint32_t { ENDS, PLAYS, STOPS, GETS_LOUDER, GETS_HIGHER };
    for (Playing *one = self->first; one && one->next;) {   // (what is over)
        Playing *const next = one->next->next ? one->next : nullptr;
        if (Playing *const its = one->its; !its->is_begun) {
            unlink((Node *)one);
            if (Playing *const gone = one->its) {
                of(SOUND_ENDED, &gone->unknown[0]);
                destroyed(gone);
            }
        }
        one = next;
    }
    const float loud = self->loud, pitch = self->pitch, now = kept((Exact)by + self->time);
    self->time = now;
    const auto towards = [&](float &its, float next, float when, bool is_past) {
        if (is_past) its = next;
        else if (by > 0) its = (float)(((Exact)next - its) * by / ((Exact)when - now + by) + its);
    };
    towards(self->loud, self->loud_next, self->loud_when, now >= self->loud_when);
    towards(self->pitch, self->pitch_next, self->pitch_when, now > self->pitch_when);

    while (self->script && *self->script <= self->time) {
        const float *const line = self->script;
        const uint32_t does = in((void *)line, 4);
        self->script = line + 2;
        const auto next_set = [&](float &its, float &next, float &when) {
            next = line[2], when = line[3];
            self->script = line + 4;
            if (when <= self->time) its = next;
        };
        switch (does) {
        case ENDS: self->script = nullptr; break;
        case STOPS: of(STOPPED, self); break;
        case GETS_LOUDER: next_set(self->loud, self->loud_next, self->loud_when); break;
        case GETS_HIGHER: next_set(self->pitch, self->pitch_next, self->pitch_when); break;
        case PLAYS: {
            if (self->how & ONE_AT_A_TIME && self->first->next) break;
            volatile double any_one = (double)(luck() * self->sounds->many);
            Exact which = any_one;
            __asm__("frndint" : "+t"(which));
            void *const sound = self->sounds->all[whole(any_one >= which ? which : which - 1)];
            if (!sound) break;
            float near_by = at<float>(NEAR_BY), far_off = at<float>(FAR_OFF);
            uint32_t more = 0;
            if (const HeardFrom *const heard = self->heard) {
                if (heard->near_by >= 0) near_by = heard->near_by;
                if (heard->far_off >= 0) far_off = heard->far_off;
                more = heard->unknown;
            }
            void *const room = memory(SOUND_SIZE);
            Playing *const its = room ? tell<Playing *>(SOUND_MADE, room, sound, whose, near_by, far_off, more) : nullptr;
            Playing *const last = self->last;
            its->next = last->next, last->next->before = its;
            its->before = last, last->next = its;
            higher(its, self->pitch);
            louder(its, self->loud);
            its->is_begun = 1;
            if (!its->group) its->is_alone = 1;
            else if (!its->is_going) {
                tell(BEGUN, its->player, its->player + PLAYER_WHERE);
                its->is_going = 1, its->played = 0;
            }
            break;
        }
        }
    }
    Playing *const last = self->last;
    if (!last || !last->before) return;
    if (self->how & IS_SILENT) louder(last->its, 0);
    else if (self->loud != loud) louder(last->its, self->loud);
    if (self->pitch != pitch) higher(last->its, self->pitch);
}

// ---- 0x90ba10 ----
// A picture laid on each of some squares of the land, a little above it: as many at once as the card's numbers reach.
struct LaidOn { int32_t x, z; float middle_x, middle_z, size; };
struct Laid { uint32_t unknown; const LaidOn *all; uint32_t unknown_two; int32_t many; uint32_t unknown_three[2]; void *look; uint32_t unknown_four[4]; uint32_t shown_as; };
static_assert(__builtin_offsetof(Laid, look) == 0x18 && __builtin_offsetof(Laid, shown_as) == 0x2c);
void __fastcall laid_on_land(const Laid *self) {
    g_repeats_zzzzzzzzzzb++;
    enum : uint32_t { CORNERS_OF = 0x2c, LIES_AS = 0x30, COLOUR = 0x402c40, SHAPE = 0xbe8fe0, ALL_THERE_IS = 0x40000000 };
    enum : int32_t { MOST = 0x3fff };
    if (!self->look || self->many <= 0) return;
    const uint32_t picture = first_picture(self->look);
    uint8_t *const land = grid_known();
    struct { Mark at; uint32_t unknown; } corners[4], up[4];
    for (int32_t from = 0, until = self->many < MOST ? self->many : MOST; until > from;) {
        const int32_t count = until - from;
        void *const vertices = card_vertices(count * 4);
        MeshCorner *const all = card_opened<MeshCorner>(vertices, count * 4);
        if (all) {
            MeshCorner *to = all;
            for (int32_t i = from; i < until; i++, to += 4) {
                const LaidOn &its = self->all[i];
                if (its.x < 0 || its.x >= land[ACROSS] || its.z < 0 || its.z >= land[ALONG]) continue;
                uint32_t room;
                const uint32_t colour = *tell<const uint32_t *>(COLOUR, &room, 0.8f, 0.8f, 0.8f, 1.0f);
                ask(land, CORNERS_OF, &corners, (uint32_t)(uint8_t)its.x, (uint32_t)(uint8_t)its.z);
                ask(land, LIES_AS, &up, (uint32_t)(uint8_t)its.x, (uint32_t)(uint8_t)its.z);
                for (uint32_t k = 0; k < 4; k++) {
                    const Mark &corner = corners[k].at;
                    const Exact by = (Exact)1.0f / its.size, across = ((Exact)corner.x - its.middle_x) * by;
                    const float along = kept(((Exact)corner.z - its.middle_z) * by);
                    MeshCorner &made = to[k];
                    memcpy(&made.x, &corner, sizeof corner), memcpy(&made.nx, &up[k].at, sizeof up[k].at);
                    made.y = (float)((Exact)corner.y + 0.1f);
                    made.colour = colour;
                    in<float>(&made, 0x1c) = (float)(across * 0.5f + 0.5f), in<float>(&made, 0x20) = (float)((Exact)along * 0.5f + 0.5f);
                }
            }
            card_closed(vertices);
        }
        void *const numbers = card_numbers(count * 6);
        uint16_t *const numbers_all = card_opened<uint16_t>(numbers, count * 6);
        if (numbers_all) {
            static constexpr uint8_t TWO_TRIANGLES[] = {0, 2, 1, 1, 2, 3};
            uint16_t *to = numbers_all;
            for (int32_t i = 0; i < count; i++)
                for (const uint8_t corner : TWO_TRIANGLES) *to++ = (uint16_t)(i * 4 + corner);
            card_closed(numbers);
        }
        if (all && numbers_all) {
            void *const screen = at<void *>(SCREEN);
            const PictureLooks looks(picture);
            ask(screen, LOOKS_PICKED, self->shown_as, looks.picked);
            void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE)(3, vertices, numbers, ALL_THERE_IS, 0, 0, 0, 0, 0, 0);
            ask(at<void *>(SCREEN), DRAWS, shape);
            if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
        }
        card_dropped(numbers);
        card_dropped(vertices);
        from = until;
        until = until + MOST > self->many ? self->many : until + MOST;
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xab16c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x8b, 0x81};
REWRITE("RepeatsZZZZZZZZZZB::TileOutlined", 0xab16c0, first_0xab16c0, (&tile_outlined), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0xaba730[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x33, 0x84, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZB::WaysOn", 0xaba730, first_0xaba730, (&ways_on), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x5a05c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZB::PieceDrawn", 0x5a05c0, first_0x5a05c0, (&piece_drawn), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x938030[] = {0x83, 0xec, 0x24, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x77, 0x0c, 0x85, 0xf6, 0x75, 0x10};
REWRITE("RepeatsZZZZZZZZZZB::LineAround", 0x938030, first_0x938030, (&line_around), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x8c0680[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZB::SideDivided", 0x8c0680, first_0x8c0680, (&side_divided), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0xbd44d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0xd9};
REWRITE("RepeatsZZZZZZZZZZB::LineDrawn", 0xbd44d0, first_0xbd44d0, (&line_drawn), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x847870[] = {0xa1, 0x68, 0xdc, 0x0e, 0x01, 0x83, 0xec, 0x6c, 0x85, 0xc0, 0x57, 0x8b, 0xf9, 0x74};
REWRITE("RepeatsZZZZZZZZZZB::LandAllows", 0x847870, first_0x847870, (&land_allows), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x812110[] = {0x83, 0xec, 0x18, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0x12, 0x3f, 0xc2, 0xff};
REWRITE("RepeatsZZZZZZZZZZB::RectangleGone", 0x812110, first_0x812110, (&rectangle_gone), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x978970[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZZB::PutTogether", 0x978970, first_0x978970, (&put_together), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x82e8f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x3b, 0xf5, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZB::ScriptPlayed", 0x82e8f0, first_0x82e8f0, (&script_played), &g_repeats_zzzzzzzzzzb);
static const uint8_t first_0x90ba10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZZB::LaidOnLand", 0x90ba10, first_0x90ba10, (&laid_on_land), &g_repeats_zzzzzzzzzzb);
