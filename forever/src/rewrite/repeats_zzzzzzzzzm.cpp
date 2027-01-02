// Longer ones, each of its own: visitors who use a thing step by step, the brush over the land, what came in since the last time shared out over it,
// sheets of a page, how crowded a place is (tested by tools/equiv/tests/repeats_zzzzzzzzzm.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzm;

// ---- 0x75ca40 ----
// A visitor at something that is used: they walk to their place at it, get on, use it and leave.
struct Using {
    enum State : uint32_t { NOTHING = 0, USES = 0xc };
    enum At : uint32_t { ROWS = 0x50, MOVE = 0xb8, MOVE_TIME = 0xbc, SPEED = 0x118, STATE = 0x190, STEP = 0x194, WAITS = 0x1a4, WHAT = 0x1c0, USUAL_MOVE = 0x318 };
    enum : uint32_t { KIND = 0x130b4d0, IS_CLOSED = 4, GETS_ON = 0x45 };
    uint8_t *self;
    uint32_t time;
    uint8_t *what = nullptr;

    template <class T = uint32_t> T &its(uint32_t at) const { return in<T>(self, at); }
    void stops() const { tell(0x7cd220, self, (uint32_t)NOTHING, 0u); }
    bool is_at(uint32_t step) const { return its(STATE) == USES && its(STEP) == step; }
    bool move_is_over() const { return its<float>(MOVE_TIME) > at<const float[1]>(0xfc35d8)[its(MOVE)]; }
    void moves_anew(uint32_t how) const { its(MOVE) = how, its(MOVE_TIME) = 0; }
    void starts() {
        what = part_of(self + WHAT, KIND);
        if (what) {
            uint8_t *const attraction = of<uint8_t *>(0x833850, what);
            if (in(attraction, 0x7c) & IS_CLOSED && !(in(attraction, 0x58) & 1)) what = nullptr;
        }
        if (!what) stops();
    }
    void walks_to(uint32_t place, uint32_t then) const {   // and stands as it does
        enum : uint32_t { PLACE_AT = 0x81cb60, STANDS = 0x7c2f90, WALKS = 0x7c2f40 };
        of(0x7c3100, self);
        alignas(16) Matrix there;
        tell(PLACE_AT, what, &there, place);
        const auto ahead = [&there](uint32_t axis) -> Exact { return (Exact)there[axis] * 0.0f + there[4 + axis] * 0.0f + there[8 + axis]; };
        const Place faces = {kept(ahead(0)), kept(ahead(1)), kept(ahead(2))};
        const Bits to = there.bits();
        const float seconds = *(const float *)&time;
        if (tell<uint8_t>(WALKS, self, &to, &faces, kept((Exact)seconds * its<float>(SPEED)))) {
            of(STANDS, self);
            return;
        }
        tell(PLACE_AT, what, self + ROWS, place);
        moves_anew(GETS_ON);
        its(STEP) = then;
    }
    void ends() const {   // (they do as they usually do, when nothing else)
        if (its(STATE) != NOTHING) return;
        its(WAITS) = 0;
        ask(self, 0x13c);
        moves_anew(its(USUAL_MOVE));
    }
};
void __thiscall uses_one_place(uint8_t *self, uint32_t time) {
    g_repeats_zzzzzzzzzm++;
    enum Steps : uint32_t { WALKS_THERE, SITS, GETS_ON, GETS_OFF, CHOOSES };
    enum : uint32_t { PLACE = 0x2b8, MAY_CHOOSE = 0x158, FREE_PLACE = 0x81cb30, TAKEN_BY = 0x81d6e0, IS_FIRST = 0x81ce40, IS_SECOND = 0x81cf00, LEFT = 0x75a550, MOVE_FIRST = 0x40, MOVE_SECOND = 0x43, MOVE_OTHER = 0x46 };
    Using visitor = {self, time};
    visitor.starts();
    void *const what = visitor.what;
    uint32_t &step = visitor.its(Using::STEP), &place = visitor.its(PLACE);
    if (visitor.is_at(CHOOSES)) {
        if (ask<uint8_t>(self, MAY_CHOOSE)) {
            place = of(FREE_PLACE, what);
            if ((int32_t)place >= 0) {
                tell(TAKEN_BY, what, place, self);
                step = WALKS_THERE;
            }
        }
        if (step != WALKS_THERE) visitor.stops();
    }
    if (visitor.is_at(WALKS_THERE)) visitor.walks_to(place, GETS_ON);
    if (visitor.is_at(GETS_ON) && visitor.move_is_over()) step = SITS;
    if (visitor.is_at(SITS)) {
        const bool is_first = tell(IS_FIRST, what, place) != 0, is_second = tell(IS_SECOND, what, place) != 0;
        visitor.its(Using::MOVE) = is_first ? MOVE_FIRST : is_second ? MOVE_SECOND : MOVE_OTHER;
    }
    if (visitor.is_at(GETS_OFF) && visitor.move_is_over()) {
        tell(LEFT, what, place);
        visitor.stops();
    }
    visitor.ends();
}
// The same with all its places taken by one visitor: who waits for it, and does what it is there for until that is done.
void __thiscall uses_all_places(uint8_t *self, uint32_t time) {
    g_repeats_zzzzzzzzzm++;
    enum Steps : uint32_t { STARTS, GOES, WALKS_TO_IT, GETS_ON, DOES_IT, GETS_OFF };
    enum Gone : uint32_t { LOST = 1, THERE = 2 };
    enum : uint32_t { NEEDS = 0x4d8, WHERE = 0x120, PLACES = 0x68, GOES_TO = 0x7c9e60, GONE = 0x7c4970, FREE_PLACES = 0x81cb00, TAKEN_BY = 0x81d6e0, LEFT = 0x75a550, MOVE_DOES = 0x46 };
    Using visitor = {self, time};
    visitor.starts();
    uint8_t *const what = visitor.what;
    uint32_t &step = visitor.its(Using::STEP);
    if (visitor.is_at(STARTS)) {
        const Bits there = in<Bits>(of<uint8_t *>(0x833850, what), WHERE);
        if (tell<uint8_t>(GOES_TO, self, &there)) step = GOES;
        else visitor.stops();
    }
    if (visitor.is_at(GOES)) {
        of(0x7c3100, self);
        const uint32_t gone = tell(GONE, self, time);
        if (gone == LOST) visitor.stops();
        if (gone == THERE) {
            if (in(what, PLACES) == of(FREE_PLACES, what)) {
                for (int32_t i = in<int32_t>(what, PLACES) - 1; i >= 0; i--) tell(TAKEN_BY, what, i, self);
                step = WALKS_TO_IT;
            } else visitor.stops();
        }
    }
    if (visitor.is_at(WALKS_TO_IT)) visitor.walks_to(0, GETS_ON);
    if (visitor.is_at(GETS_ON) && visitor.move_is_over()) step = DOES_IT;
    if (visitor.is_at(DOES_IT)) {
        float &needs = visitor.its<float>(NEEDS);
        visitor.its(Using::MOVE) = MOVE_DOES;
        if (needs > 0.1f) needs = kept(needs - (Exact)*(const float *)&time * 0.03f);
        else step = GETS_OFF;
    }
    if (visitor.is_at(GETS_OFF) && visitor.move_is_over()) {
        for (int32_t i = in<int32_t>(what, PLACES) - 1; i >= 0; i--) tell(LEFT, what, i);
        visitor.stops();
    }
    visitor.ends();
}

// ---- 0x8f93a0 ----
// The squares of the land under a brush: as many as it is wide each way, no further than the land goes; of a single square, the part that is pointed at.
enum Part_of_square : uint32_t { ALL_OF_IT, LOW_X, HIGH_X, LOW_Z, HIGH_Z, LOW_X_LOW_Z, HIGH_X_LOW_Z, LOW_X_HIGH_Z, HIGH_X_HIGH_Z };
Part_of_square part_pointed_at(Exact x, Exact z) {
    const float low = 0.25f, high = 0.75f;
    if (x < low) return z < low ? LOW_X_LOW_Z : z > high ? LOW_X_HIGH_Z : LOW_X;
    if (x > high) return z < low ? HIGH_X_LOW_Z : z > high ? HIGH_X_HIGH_Z : HIGH_X;
    return z < low ? LOW_Z : z > high ? HIGH_Z : ALL_OF_IT;
}
struct Brush {
    uint8_t unknown[0x130];
    float x, unknown_too, z;
    uint8_t unknown_three[4];
    uint8_t is_over_land, unknown_four[0xb];
    const float *wide;
    uint32_t part;
    uint8_t first[2], last[2];   // (column and row)
};
static_assert(__builtin_offsetof(Brush, wide) == 0x14c && __builtin_offsetof(Brush, last) == 0x156);
void __thiscall brush_moved(Brush *self, uint32_t from) {
    g_repeats_zzzzzzzzzm++;
    enum : uint32_t { POINTED_AT = 0x8d6e90, SQUARE_AT = 0x8bcc90, MARKED = 0x8d34d0, IS_MARKED = 0x60 };
    uint8_t *const land = called<uint8_t *>(0x40a090);
    made_known(land);
    uint8_t *const grid = in<uint8_t *>(land, ITS_GRID);
    self->is_over_land = self->wide ? tell<uint8_t>(POINTED_AT, land, from, &self->x, 0u) : 0;
    if (!self->is_over_land) {
        in(land, IS_MARKED) = 0;
        return;
    }
    tell(SQUARE_AT, grid, *(const uint32_t *)&self->x, *(const uint32_t *)&self->z, &self->first[0], &self->first[1]);
    const uint8_t wide = (uint8_t)whole(below(*self->wide)), after = wide >> 1, before = (uint8_t)((wide - 1) >> 1);
    for (uint32_t way = 0; way < 2; way++) {
        const uint8_t middle = self->first[way], many = grid[ACROSS + way];
        uint8_t last = middle + after, first = middle - before;
        if (last >= many || last < middle) last = many - 1;   // (bytes: it may have gone round)
        if (first > last) first = 0;
        self->first[way] = first, self->last[way] = last;
    }
    self->part = ALL_OF_IT;
    if (self->first[0] == self->last[0] && self->first[1] == self->last[1]) {
        const float grid_wide = in<float>(grid, WIDE), grid_deep = in<float>(grid, DEEP);
        const float x = kept(((Exact)self->x - in<float>(grid, LEFT) - (Exact)self->first[0] * grid_wide) / grid_wide);
        self->part = part_pointed_at(x, ((Exact)self->z - in<float>(grid, FRONT) - (Exact)self->first[1] * grid_deep) / grid_deep);
    }
    tell(MARKED, land, self->part, (uint32_t)self->first[0], (uint32_t)self->first[1], (uint32_t)self->last[0], (uint32_t)self->last[1]);
}

// ---- 0xc009b0 ----
// What came in since the last time (keys, the mouse) done in the order it came, the time that passed shared out over it. What is left of the time.
struct CameIn { uint32_t what, about, when, order, unknown; };
static_assert(sizeof(CameIn) == 0x14);
struct Inputs {
    uint8_t unknown[0x144];
    void *first_of_all;
    void *all[7];
    int32_t many;
    uint8_t unknown_two[0xc];
    uint32_t last_time;
};
static_assert(__builtin_offsetof(Inputs, many) == 0x164 && __builtin_offsetof(Inputs, last_time) == 0x174);
Exact __thiscall inputs_done(Inputs *self, float time) {
    g_repeats_zzzzzzzzzm++;
    enum : uint32_t { MOST = 64, TIME_NOW = 0xf26188, IS_SHARED_OUT = 0x10f2ec2, TAKEN = 0xbffdc0, IS_TAKEN = 0x18, DONE = 0x1c, TIME_PASSED = 0xbd2b80 };
    CameIn came[7][MOST];
    int32_t many[7] = {}, next[7] = {};
    for (int32_t i = 0; i < self->many; i++) {
        many[i] = tell<int32_t>(TAKEN, self->all[i], came[i]);
        ask(self->all[i], IS_TAKEN);
    }
    const uint32_t now = at<uint32_t(__stdcall *)()>(TIME_NOW)();
    const uint32_t passed = now - self->last_time;
    const float each = passed ? kept(1 / (Exact)passed) : 0;   // (how much of the time one tick is)
    float until = 0;
    if (self->first_of_all) of(0xc00880, self->first_of_all);
    if (at<uint8_t>(IS_SHARED_OUT)) {
        for (;;) {
            int32_t from = -1, order = -1;
            for (int32_t i = 0; i < self->many; i++)
                if (next[i] < many[i] && (from == -1 || (int32_t)(came[i][next[i]].order - order) <= 0)) from = i, order = came[i][next[i]].order;
            if (from == -1) break;
            CameIn &its = came[from][next[from]];
            ask(self->all[from], DONE, &its);
            const float then = kept((Exact)(int32_t)(its.when - self->last_time) * each * time);
            const float after = then > 0.0f ? then : 0, no_later = time > after ? after : time;
            const float step = kept((Exact)no_later - until);
            until = no_later;
            tell(TIME_PASSED, self, step > 0.0f ? step : 0.0f);
            next[from]++;
        }
    } else {
        for (int32_t i = 0; i < self->many; i++)
            for (int32_t k = 0; k < many[i]; k++) ask(self->all[i], DONE, &came[i][k]);
        tell(TIME_PASSED, self, 0.0f);
    }
    self->last_time = now;
    return (Exact)time - until;
}

// ---- 0xb49b70 ----
// Something that a visitor lets fall, from where it leaves them to the ground: its looks made or moved along, those told that live by it, and what it does.
void __thiscall falls_from_visitor(uint8_t *self, const uint32_t *about) {
    g_repeats_zzzzzzzzzm++;
    enum At : uint32_t { WHOSE = 0x64, HOW = 0x80, LOOKS = 0x88, SHADOW = 0x8c, ITS_PLACE = 0xc, MOVED = 0x90, WHOLE = 0x44 };
    enum How : uint32_t { FIRST, SECOND, THIRD, FOURTH, FIFTH, FADES = 6 };
    enum : uint32_t { ALL_LOOKS = 0x8ea330, KIND = 0x8ea090, MADE = 0x8eb0f0, SHOWN = 0x8e8460, LONG = 0x8e83b0, STRONG = 0x8e81e0, PUT = 0x8e8140, KINDS = 0x130bb48 };
    Place from = at<const Place>(0x13d29c0), to = from;
    ((void(__fastcall *)(uint32_t, Place *, Place *))0x864150)(in(in<void *>(self, WHOSE), ITS_PLACE), &from, &to);
    uint8_t *const whose = in<uint8_t *>(self, WHOSE);
    const Place &by = in<const Place>(whose, MOVED);
    Place *const ends[] = {&from, &to};
    for (Place *const its : ends) its->x = kept((Exact)by.x + its->x), its->y = kept((Exact)its->y + by.y), its->z = kept((Exact)its->z + by.z);
    void *const looks = called<void *>(ALL_LOOKS);
    uint32_t &own = in(self, LOOKS);
    if ((int32_t)own < 0) {
        Found blob;
        tell(0x403f30, &blob, words(0xf720ec), (uint32_t)KINDS, 1u);
        uint8_t *const kind = tell<uint8_t *>(KIND, looks, blob.its);
        own = tell(MADE, looks, &from, &to, kind ? kind + 4 : nullptr, 1u, 1u, in(self, SHADOW), 1u);
        tell(SHOWN, looks, own, 1u);
        tell(LONG, looks, own, kept(((Exact)to.y - from.y) * 10.0f));
        tell(STRONG, looks, own, 1.0f);
    } else {
        tell(PUT, looks, own, &from, &to);
        if (in(self, HOW) == FADES && in(self, WHOSE)) tell(STRONG, looks, own, kept(1 - (Exact)in<float>(in<void *>(self, WHOSE), MOVED + 4) * 0.25f));
    }
    tell(0x9fb360, in<void *>(called<void *>(0x425920), 0x78), in(self, SHADOW), &from, &to);
    void *const all = self - WHOLE;
    switch (in(self, HOW)) {
    case FIRST: ask(all, 0x1c, about[0]); break;
    case SECOND: ask(all, 0x20, about[0]); break;
    case THIRD: ask(all, 0x24, about[3]); break;
    case FOURTH: ask(all, 0x28, about[3]); break;
    case FIFTH: ask(all, 0x2c, about[3]); break;
    default: break;
    }
}

// ---- 0x686260 ----
// The buttons beside the rows of a list, one to delete each: as many as there are rows to be seen, below one another.
void __thiscall delete_buttons_made(uint8_t *self, int32_t many) {
    g_repeats_zzzzzzzzzm++;
    enum At : uint32_t { MANY_BEFORE = 0x274, LINE_HIGH = 0x2a4, INSIDE = 0x104, LIST_LEFT = 0x180, LIST_RIGHT = 0x188, BUTTONS = 0x578, BUTTONS_MANY = 0x57c, ITS_TIP = 0x9c };
    enum : uint32_t { SIZE = 0x140, ROOM = 0x6856e0, NAMED = 0x6a39d0, MADE = 0x685bd0, LOOKS = 0x12f843c, FONT = 0x13037e0, CALLS = 0x67b4b0, CALLED = 0x12fb8dc, IS_TOLD = 0x67b800, TELLS = 0x12fb8e4, PUT = 0x6b1640, TO_LEFT_TOP = 6 };
    if ((uint32_t)many == in(self, MANY_BEFORE)) return;
    uint8_t **&buttons = in<uint8_t **>(self, BUTTONS);
    int32_t &buttons_many = in<int32_t>(self, BUTTONS_MANY);
    if (buttons_many > 0)
        for (int32_t i = 0, before = buttons_many; i < before; i++) deleted(buttons[i]);
    if (buttons_many > 0) {
        if (buttons) freed(buttons);
        buttons_many = 0, buttons = nullptr;
    }
    tell(ROOM, self + BUTTONS, many);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *button = nullptr;
        if (void *const room = memory(SIZE)) {
            const Text kind(wide_text("CampaignDelete"));
            Text name(nullptr);
            tell(NAMED, &name.block, &kind.block, self, at(LOOKS));
            button = tell<uint8_t *>(MADE, room, 0u, &name.block, self);
        }
        buttons[i] = button;
        {
            const GameTextRef tip("FD_TT_CampaignDelete");
            tell(0xbd14e0, buttons[i] + ITS_TIP, &tip);
        }
        tell(0x67a7a0, buttons[i], 1u);
        tell(CALLS, buttons[i], (uint32_t)CALLED, 1u);
        tell(IS_TOLD, buttons[i], at(TELLS), 1u);
        uint8_t *const its = buttons[i], *const font = at<uint8_t *>(FONT);
        const Exact left = (Exact)in<float>(self, LIST_RIGHT) - in<float>(self, LIST_LEFT) - 15.0f - wide(its) - 2.0f;
        const Exact top = ((Exact)in<float>(font, 8) + in<float>(font, 4)) * in<float>(self, LINE_HIGH) * (-1 - i);
        const Rect where = {kept(left), kept(top), kept(wide(its) + left), kept(high(its) + top)};
        tell(PUT, its, (uint32_t)TO_LEFT_TOP, self + INSIDE, &where);
    }
}

// ---- 0x5003f0 ----
// How much of its thrill something loses to what stands close to it: none when there is much of it about, more below the ground.
Exact __fastcall lost_to_scenery(uint8_t *self) {
    g_repeats_zzzzzzzzzm++;
    enum At : uint32_t { WHAT = 0xb4, IS_TRACK = 0xb8, TRACK = 0xbc, LOOKS_FOR = 0x100, WORTH = 0x198, WORTH_MANY = 0x1a0 };
    enum : uint32_t { PIECE_PART = 0x40, KIND = 0x94, IS_STATION = 3, IS_STATION_TOO = 0x40, NOWHERE = 7, THEME = 0xa4, HEIGHTS = 0x1106d08, AROUND = 5, ABOUT = 0x44cc40, LOOKED_AT = 0x48c620 };
    int32_t column, row, height;
    if (in(self, IS_TRACK)) {   // (where its station is)
        uint8_t *piece = of<uint8_t *>(0x5d4fd0, of<void *>(0x59b030, in<void *>(self, TRACK)));
        bool is_found = false;   // (the last one of those next to one another)
        for (; piece; piece = piece_before(piece)) {
            const uint8_t *const kind = ask<const uint8_t *>(piece + PIECE_PART, KIND);
            if ((in((void *)kind, 0x10) == IS_STATION || kind[0x18] & IS_STATION_TOO) && in((void *)kind, 0x64) != NOWHERE) {
                const int32_t *const where = (const int32_t *)(piece + 0x64);
                column = where[0], row = where[1], height = where[2], is_found = true;
            } else if (is_found) break;
        }
        if (!is_found) return 0;
    } else {
        uint8_t *const placed = tell<uint8_t *>(0x5316a0, in<void *>(self, WHAT), 0u);
        if (!placed) return 0;
        int32_t box[6];
        of(0x843900, box);
        ask(placed + PIECE_PART, 0x1c, box);
        column = (box[0] + box[2]) / 2, row = (box[1] + box[3]) / 2, height = box[4];
    }
    float lowest, highest;
    tell(0x8bcf80, grid_known(), column, row, &lowest, &highest);
    const float ground = kept((Exact)at<float>(HEIGHTS) * lowest);
    Exact above = ground;
    __asm__("frndint" : "+t"(above));
    if (!((Exact)ground <= above)) above += 1;
    const float below_ground = height < whole(kept(above)) ? 0.17021278f : 0;
    in(self, WORTH_MANY) = 0;
    for (int32_t x = -(int32_t)AROUND; x <= (int32_t)AROUND; x++)
        for (int32_t z = -(int32_t)AROUND; z <= (int32_t)AROUND; z++) {
            in(self, LOOKS_FOR) = 3;
            if (column + x < 0 || column + x >= grid_known()[ACROSS] || row + z < 0 || row + z >= grid_known()[ALONG]) continue;
            tell(LOOKED_AT, called<void *>(ABOUT), column + x, row + z, self);
        }
    const int32_t many = in<int32_t>(self, WORTH_MANY);
    if (!many) return below_ground;
    const float *const worth = in<const float *>(self, WORTH);   // (of each theme)
    int32_t best = 0;
    Exact sum = 0;
    for (int32_t i = 0; i < many; i++)
        if (sum < worth[i]) best = i, sum = worth[i];
    if (best > 0)   // (what it is besides takes from that)
        for (int32_t i = 1; i < many; i++)
            if (i != best) sum -= worth[i];
    const float all = kept(sum);
    const int32_t own = ask<int32_t>(in<void *>(self, WHAT), THEME);
    const Exact counts = !own ? (Exact)all : own == best ? (Exact)all + all : best ? (Exact)all * 0.5f : (Exact)all;
    if (!(counts > 0.0f)) return below_ground;
    const float part = kept(counts * 0.01f);
    return kept((Exact)(1.0f > part ? part : 1.0f) + below_ground);
}

// ---- 0x6948f0 ----
// A sheet laid on the page within the one before it, and what follows moved and sized with it; with a picture, that is drawn on it.
struct Sheet {
    Rect where;
    uint32_t within[4];
    float left, top, by_wide, by_deep;
    uint32_t picture;
    float clear;
    uint32_t unknown[2];
};
struct SheetPiece {
    Rect where;
    uint32_t how;
    uint16_t number, next;   // (free ones and those to be drawn are chained by their numbers)
    float clear;
    uint32_t within[4], picture, colour, all_of_it, unknown[2];
};
static_assert(sizeof(Sheet) == 0x40 && sizeof(SheetPiece) == 0x40 && __builtin_offsetof(SheetPiece, picture) == 0x2c);
enum : uint32_t { PIECES = 0x12f84cc, PIECES_MANY = 0x12f84d0, FREE_PIECE = 0x10eedb4, FIRST_PIECE = 0x10eedcc, LAST_PIECE = 0x10eedce, SHEETS = 0x12f8614, SHEETS_ROOM = 0x12f8618, SHEETS_MANY = 0x12f861c };
enum : uint16_t { NO_PIECE = 0xffff };
SheetPiece &sheet_piece(uint32_t which) { return at<SheetPiece *>(PIECES)[which]; }
SheetPiece &free_piece() {   // (more of them made when there is none)
    enum : uint32_t { MORE = 0x100 };
    uint16_t &first_free = at<uint16_t>(FREE_PIECE);
    uint16_t which = first_free;
    if (which == NO_PIECE) {
        const uint32_t before = at(PIECES_MANY), after = before + MORE;
        tell(0x6930b0, (void *)PIECES, after);
        for (uint32_t i = before; i < after; i++) sheet_piece(i).number = (uint16_t)i, sheet_piece(i).next = (uint16_t)(i + 1);
        sheet_piece(after - 1).next = NO_PIECE;
        which = (uint16_t)before;
    }
    first_free = sheet_piece(which).next;
    return sheet_piece(which);
}
void put_last(SheetPiece &its) {
    if (at<uint16_t>(FIRST_PIECE) == NO_PIECE) at<uint16_t>(FIRST_PIECE) = its.number;
    else sheet_piece(at<uint16_t>(LAST_PIECE)).next = its.number;
    at<uint16_t>(LAST_PIECE) = its.number;
    its.next = NO_PIECE;
}
uint8_t __stdcall sheet_laid(const Rect *where, const float *moved, const float *sized, uint32_t picture, const uint32_t *within, float clear) {
    g_repeats_zzzzzzzzzm++;
    enum : uint32_t { ALL_OF_PICTURE = 0x10eedbc, MORE = 8, CUT_TO_BEFORE = 0x691d80, RECT_AS = 0xbe7450, KIND = 0xfb, IS_PICTURE = 4 };
    if (picture && !within) within = &at<const uint32_t>(ALL_OF_PICTURE);
    uint32_t &many = at(SHEETS_MANY);
    if (many == at(SHEETS_ROOM)) tell(0x693300, (void *)SHEETS, many + MORE);
    Sheet &its = at<Sheet *>(SHEETS)[many];
    if (!many) {
        tell(RECT_AS, &its, where);
        its.left = moved[0], its.top = moved[1];
        its.clear = clear, its.picture = picture;
        its.by_wide = sized ? sized[0] : 1, its.by_deep = sized ? sized[1] : 1;
        if (picture) memcpy(its.within, within, sizeof its.within);
    } else {
        const bool is_seen = tell<uint8_t>(CUT_TO_BEFORE, (void *)SHEETS, where, within, 0u, &its, its.within, 0u, &its.clear) != 0;
        const Sheet &before = at<Sheet *>(SHEETS)[many - 1];
        its.left = kept((Exact)moved[0] * before.by_wide + before.left), its.top = kept((Exact)moved[1] * before.by_deep + before.top);
        its.picture = picture;
        if (clear >= 0.0f) its.clear = its.clear >= 0.0f ? kept((Exact)clear + its.clear) : clear;
        its.by_wide = sized ? kept((Exact)sized[0] * before.by_wide) : before.by_wide;
        its.by_deep = sized ? kept((Exact)before.by_deep * sized[1]) : before.by_deep;
        if (!is_seen) return 0;
    }
    many++;
    if (!picture) return 1;
    SheetPiece &piece = free_piece();
    const Sheet &own = at<Sheet *>(SHEETS)[many - 1];
    tell(RECT_AS, &piece, &own);
    piece.how = (piece.how & ~(uint32_t)KIND) | IS_PICTURE;
    piece.clear = own.clear, piece.picture = picture;
    memcpy(piece.within, own.within, sizeof piece.within);
    piece.colour = 0xffffffff, piece.all_of_it = 0x7f;
    put_last(piece);
    return 1;
}

// ---- 0xc9b600 ----
// What is in a list drawn as shadows are, all of it seen from one place, with an effect found by a number of each thing's; and the list emptied.
struct ShadowLooks {
    uint32_t zero = 0, unknown, one = 0x3f800000, three = 3, nothing[2] = {}, pass, unknown_two, none = 0, are_on[3] = {1, 1, 1}, eight = 8, no = 0, masks[2] = {0xff, 0xff}, last = 0;
};
static_assert(sizeof(ShadowLooks) == 0x44 && __builtin_offsetof(ShadowLooks, last) == 0x40);
struct SeenFrom { uint8_t unknown[0x50]; Matrix view, other; };
struct Cast { uint32_t unknown[3]; uint8_t *shape; SeenFrom *from; uint32_t effect; };
struct CastNode { CastNode *next, *before; const Cast *what; };
struct CastList { CastNode *first; uint32_t many, unknown; CastNode end; };
struct EffectFor {   // what an effect is found by: a number and the pass
    uint32_t words[3];
    EffectFor(const uint32_t &effect, const uint32_t &pass) {
        const char unused = 0, *const u = &unused;
        tell(0xc73150, this, &effect, &pass, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    }
};
void __thiscall shadows_drawn(uint8_t *self, int32_t pass, const Matrix *view, const Matrix *other, CastList *list) {
    g_repeats_zzzzzzzzzm++;
    enum At : uint32_t { EFFECTS = 0x500, LIGHTS = 0x1cac, CHANGED = 0x1cb0, LOOKS = 0x2134, FROM = 0x2138 };
    enum : uint32_t { SHADOW_PASS = 0xf, EFFECT_SET = 0xb0, DRAWN = 0xc96dc0 };
    if (!list->first || !list->first->next) return;
    ShadowLooks looks;
    looks.pass = 1u << (pass & 31);
    in<const ShadowLooks *>(self, LOOKS) = &looks;
    in(self, LIGHTS) = ~0u, in(self, CHANGED) = 6;
    for (const CastNode *node = list->first; node && node->next; node = node->next) {
        const Cast &its = *node->what;
        its.from->view = *view;
        its.from->other = *other;
        if (its.from != in<SeenFrom *>(self, FROM)) in(self, CHANGED) |= 1, in<SeenFrom *>(self, FROM) = its.from;
        const uint32_t which = SHADOW_PASS;
        const EffectFor effect(its.effect, which);
        ask(self, EFFECT_SET, in(self, EFFECTS), &effect);
        tell(DRAWN, self, its.shape);
        uint8_t *const shape = its.shape;
        if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
    }
    list->many = 0;
    list->first = &list->end;
    list->end.before = (CastNode *)list;
    list->end.next = nullptr;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x75ca40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZM::UsesOnePlace", 0x75ca40, first_0x75ca40, (&uses_one_place), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0x7ec8f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZM::UsesAllPlaces", 0x7ec8f0, first_0x7ec8f0, (&uses_all_places), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0x8f93a0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xe2, 0x0c, 0xb1, 0xff};
REWRITE("RepeatsZZZZZZZZZM::BrushMoved", 0x8f93a0, first_0x8f93a0, (&brush_moved), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0xc009b0[] = {0xb8, 0x6c, 0x23, 0x00, 0x00, 0xe8, 0xb6, 0xcd, 0x1d, 0x00, 0x33, 0xc0, 0x89, 0x44};
REWRITE("RepeatsZZZZZZZZZM::InputsDone", 0xc009b0, first_0xc009b0, (&inputs_done), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0xb49b70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa8, 0x4c, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZM::FallsFromVisitor", 0xb49b70, first_0xb49b70, (&falls_from_visitor), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0x686260[] = {0x6a, 0xff, 0x68, 0xc0, 0xa3, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZM::DeleteButtonsMade", 0x686260, first_0x686260, (&delete_buttons_made), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0x5003f0[] = {0x83, 0xec, 0x40, 0x8b, 0x81, 0xb8, 0x00, 0x00, 0x00, 0x85, 0xc0, 0x53, 0x55, 0x56};
REWRITE("RepeatsZZZZZZZZZM::LostToScenery", 0x5003f0, first_0x5003f0, (&lost_to_scenery), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0x6948f0[] = {0x53, 0x8b, 0x5c, 0x24, 0x14, 0x85, 0xdb, 0x55, 0x8b, 0x6c, 0x24, 0x1c, 0x56, 0x57};
REWRITE("RepeatsZZZZZZZZZM::SheetLaid", 0x6948f0, first_0x6948f0, (&sheet_laid), &g_repeats_zzzzzzzzzm);
static const uint8_t first_0xc9b600[] = {0x83, 0xec, 0x68, 0x53, 0x55, 0x56, 0x8b, 0xb4, 0x24, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZZZZZM::ShadowsDrawn", 0xc9b600, first_0xc9b600, (&shadows_drawn), &g_repeats_zzzzzzzzzm);
