// More of the larger ones: things drawn as one shape, a pool tile's pieces, a track's end looked for, sounds read from a file, a square of land raised,
// pictures in a list, letters of a text found by where they are and where they are found.
#include "card_buffers.h"
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "pool_places.h"

namespace {
volatile long g_repeats_zzzzzzzzzzc;
struct Point3 { float x, y, z; };

// ---- what the two below share: a model's corners moved to where it is, its numbers after those already there ----
struct Corners { uint8_t unknown[0x24]; };
struct Model { uint8_t unknown[0x18]; int32_t corners_many, numbers_many; const Corners *corners; const int32_t *numbers; };
enum : uint32_t { AS_IT_IS = 0xffffffff, SHOWN_IN = 0x1400318, GROUP_SHOWN_IN = 0x1408b88 };
Corners *moved_to(Corners *to, const Model &model, const float *place, uint32_t colour) {   // (four numbers at once where the processor can)
    enum : uint32_t { HAS_FOUR_AT_ONCE = 0x130bc95, AT_ONCE = 0x856830, ONE_BY_ONE = 0x856900 };
    if (at<uint8_t>(HAS_FOUR_AT_ONCE)) ((void(__cdecl *)(Corners *, const Corners *, int32_t, const float *, uint32_t))AT_ONCE)(to, model.corners, model.corners_many, place, colour);
    else {
        uint32_t many = (uint32_t)model.corners_many, function = ONE_BY_ONE;   // (how many is given in eax)
        __asm__ volatile("pushl %[colour]\n\tpushl %[from]\n\tpushl %[to]\n\tcall *%%edx" : "+a"(many), "+c"(place), "+d"(function) : [colour] "S"(colour), [from] "D"(model.corners), [to] "b"(to) : "memory", "cc", "st");
    }
    return to + model.corners_many;
}
uint16_t *numbers_after(uint16_t *to, const int32_t *numbers, int32_t many, int32_t first) {
    for (int32_t i = 0; i < many; i++) *to++ = (uint16_t)(numbers[i] + first);
    return to;
}
uint32_t how_faint(float shows) {   // (never all of it)
    enum : uint32_t { MOST = 0xfe };
    if (shows <= 0) return 0;
    return shows >= 1 ? MOST : (uint32_t)whole((Exact)shows * 254.0f);
}

// ---- 0x856d00 ----
// Things of one kind drawn together, each turned as it is, those further off than the third turned inside out.
struct Turned { float rows[4][3]; const Model *model; uint8_t unknown[0x1c]; int32_t how_fine; };
static_assert(__builtin_offsetof(Turned, model) == 0x30 && __builtin_offsetof(Turned, how_fine) == 0x50);
void __thiscall drawn_together(uint8_t *self, int32_t many) {
    g_repeats_zzzzzzzzzzc++;
    enum : uint32_t { THINGS = 0x140 };
    enum : int32_t { TURNED_FROM = 3 };
    int32_t corners_many = 0, numbers_many = 0;
    const auto thing = [self](int32_t i) -> const Turned & { return *in<const Turned *const *>(self, THINGS)[i]; };
    for (int32_t i = 0; i < many; i++) corners_many += thing(i).model->corners_many, numbers_many += thing(i).model->numbers_many;
    void *const corners = card_vertices((uint32_t)corners_many);
    Corners *const all = card_opened<Corners>(corners, (uint32_t)corners_many);
    if (all) {
        Corners *to = all;
        for (int32_t i = 0; i < many; i++) {
            const Turned &its = thing(i);
            alignas(16) float place[4][4];
            for (uint32_t r = 0; r < 4; r++) {
                for (uint32_t c = 0; c < 3; c++) place[r][c] = its.rows[r][c];
                place[r][3] = r == 3;
            }
            to = moved_to(to, *its.model, place[0], AS_IT_IS);
        }
        card_closed(corners);
    }
    void *const numbers = card_numbers((uint32_t)numbers_many);
    uint16_t *const numbers_all = card_opened<uint16_t>(numbers, (uint32_t)numbers_many);
    if (numbers_all) {
        uint16_t *to = numbers_all;
        int32_t first = 0;
        for (int32_t i = 0; i < many; i++) {
            const Model &model = *thing(i).model;
            const int32_t fine = thing(i).how_fine, count = model.numbers_many;
            if (fine >= TURNED_FROM) {   // (the last triangle first)
                const int32_t *from = model.numbers + count * (fine - TURNED_FROM) + count - 3;
                for (int32_t t = 0; t < count / 3; t++, from -= 3) to = numbers_after(to, from, 3, first);
            } else to = numbers_after(to, model.numbers + count * fine, count, first);
            first += model.corners_many;
        }
        card_closed(numbers);
    }
    if (all && numbers_all) card_shown(corners, numbers, (uint32_t)numbers_many, SHOWN_IN);
    card_dropped(corners);
    card_dropped(numbers);
}

// ---- 0x8583e0 ----
// Things gathered are drawn together and forgotten: all at once, or as many at a time as the card's numbers reach.
struct Gathered {
    struct One { float place[4][4]; float shows; uint32_t grey; const Model *model; uint32_t unknown; };
    uint8_t unknown[0x3c];
    const One *all;
    uint32_t unknown_two[2];
    int32_t many, corners_many, numbers_many;
};
static_assert(sizeof(Gathered::One) == 0x50 && __builtin_offsetof(Gathered, many) == 0x48);
void __stdcall gathered_drawn(Gathered *its) {
    g_repeats_zzzzzzzzzzc++;
    enum : int32_t { MOST = 0x10000 };
    enum : uint32_t { WHITE = 0xffffff, ALL_THERE_IS = 0x40000000 };
    const auto corners_put = [its](Corners *to, int32_t from, int32_t until, bool has_grey) {
        for (int32_t i = from; i < until; i++) {
            const Gathered::One &one = its->all[i];
            const uint32_t faint = how_faint(one.shows), grey = one.grey;
            to = moved_to(to, *one.model, one.place[0], has_grey ? ((faint << 8 | grey) << 8 | grey) << 8 | grey : faint << 24 | WHITE);
        }
    };
    const auto numbers_put = [its](uint16_t *to, int32_t from, int32_t until) {
        int32_t first = 0;
        for (int32_t i = from; i < until; i++) {
            const Model &model = *its->all[i].model;
            to = numbers_after(to, model.numbers, model.numbers_many, first);
            first += model.corners_many;
        }
    };
    if (its->corners_many <= MOST && its->numbers_many <= MOST) {
        void *const corners = card_vertices((uint32_t)its->corners_many);
        Corners *const all = card_opened<Corners>(corners, (uint32_t)its->corners_many);
        if (all) corners_put(all, 0, its->many, true), card_closed(corners);
        void *const numbers = card_numbers((uint32_t)its->numbers_many);
        uint16_t *const numbers_all = card_opened<uint16_t>(numbers, (uint32_t)its->numbers_many);
        if (numbers_all) numbers_put(numbers_all, 0, its->many), card_closed(numbers);
        if (all && numbers_all) card_shown(corners, numbers, (uint32_t)its->numbers_many, GROUP_SHOWN_IN);
        card_dropped(corners);
        card_dropped(numbers);
    } else
        for (int32_t from = 0; from < its->many;) {
            int32_t until = from, corners_many = 0, numbers_many = 0;
            for (; until < its->many; until++) {
                const Model &model = *its->all[until].model;
                if (corners_many + model.corners_many > MOST || numbers_many + model.numbers_many > MOST) break;
                corners_many += model.corners_many, numbers_many += model.numbers_many;
            }
            void *const corners = card_vertices((uint32_t)corners_many);
            Corners *const all = card_opened<Corners>(corners, (uint32_t)corners_many);
            if (all) corners_put(all, from, until, false);
            card_closed(corners);
            void *const numbers = card_numbers((uint32_t)numbers_many);
            uint16_t *const numbers_all = card_opened<uint16_t>(numbers, (uint32_t)numbers_many);
            if (numbers_all) numbers_put(numbers_all, from, until);
            card_closed(numbers);
            if (all && numbers_all) card_shown(corners, numbers, ALL_THERE_IS, GROUP_SHOWN_IN);
            card_dropped(corners);
            card_dropped(numbers);
            from = until;
        }
    its->many = its->corners_many = its->numbers_many = 0;
}

// ---- 0xaba180 ----
// A pool tile's pieces made again: what it had is done away with, then by its kind its edges down to the ground, its steps or its slide.
struct OfTile { uint32_t quarters, shape, size; };
OfTile wall_of_tile(uint32_t how) {   // (as the game's own takes them: in registers of its own choice)
    OfTile its;
    uint32_t function = 0xaad2f0;
    __asm__ volatile("pushl $1\n\tcall *%%ecx" : "+c"(function) : "a"(&its.shape), "d"(&its.quarters), "D"(&its.size), "S"(how) : "ebx", "memory", "cc");
    return its;
}
void __fastcall tile_pieces_made(uint8_t *self) {
    g_repeats_zzzzzzzzzzc++;
    enum At : uint32_t { FIRST_PIECE = 0x198, PIECE_ID = 0x13ce028, FACES = 0x130, KIND = 0x120, CORNERS = 0x118, STEPS = 0x124, DEEP = 0x138, IS_TO_DO = 0x20c };
    enum : uint32_t { EDGE = 0xab6000, PIECE = 0xab51d0, FLOORS = 0xab5f10, CODE = 0xbca360, WHOLE_TILE = 8 };
    enum Kind : uint32_t { CUT, FULL, STAIRS, SLOPE, LADDER, ONLY_EDGES, FIRST_OF_ITS_OWN, ITS_OWN_END = 10 };
    enum Part : uint32_t { FLOOR = 0, STAIRS_TOP = 0x46, STAIRS_MIDDLE, STAIRS_END, OWN = 0x4f, SLOPE_TOP = 0x53, SLOPE_STEP, SLOPE_END, SLOPE_SIDE, LADDER_TOP };
    while (void *const piece = other<PIECE_ID>(self, FIRST_PIECE)) ask(piece, 0, 1u);
    const uint32_t faces = in(self, FACES);
    const int32_t turn = faces == 1 ? 0 : faces == 4 ? 2 : faces == 8 ? 3 : 1;
    const auto piece = [self](uint32_t part, int32_t where, int32_t turned, int32_t a = 0, int32_t b = 0) { tell(PIECE, self, part, where, turned, a, b); };
    const auto edge = [self](uint32_t of_it, uint32_t how, int32_t where, uint32_t is_cut) { tell(EDGE, self, of_it, how, where, is_cut); };
    const auto bottom = [self] { return -in<int32_t>(self, DEEP); };
    const uint32_t kind = in(self, KIND);
    bool has_floors = kind < ONLY_EDGES;
    if (kind == CUT) {
        const uint32_t corners = in(self, CORNERS);
        for (uint32_t k = 0; k < 4; k++) {
            const uint32_t how = corners >> k * 8 & 0xff;
            if (!how) break;
            edge(how, 0, 0, 1);
            const auto wall = [&](uint32_t which, int32_t where) {
                const OfTile its = wall_of_tile(how);
                piece(((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t))CODE)(its.shape, which, its.size), where, (int32_t)its.quarters);
            };
            for (int32_t where = -1; where > bottom(); where--) wall(1, where);
            wall(2, bottom());
        }
        piece(FLOOR, bottom(), turn);
    } else if (kind < ONLY_EDGES) {
        if (kind != STAIRS && kind != LADDER) edge(WHOLE_TILE, 0, 0, 0);
        for (int32_t where = -1; where > bottom(); where--) edge(WHOLE_TILE, 1, where, 0);
        edge(WHOLE_TILE, 2, bottom(), 0);
        int32_t &steps = in<int32_t>(self, STEPS);
        enum : int32_t { LEAST = 3 };
        if (kind == STAIRS) {   // (each a quarter further round)
            if (steps < LEAST) steps = LEAST;
            piece(STAIRS_TOP, 0, turn);
            for (int32_t i = 1; i < steps - 1; i++) piece(STAIRS_MIDDLE, i, (turn - i) & 3);
            piece(STAIRS_END, steps - 1, (turn - steps + 1) & 3);
        } else if (kind == SLOPE) {
            if (steps < LEAST) steps = LEAST;
            const bool is_along = faces & 5;
            const int32_t a = is_along ? -1 : 0, b = is_along ? 0 : -1;
            piece(SLOPE_TOP, 0, turn);
            const int32_t more = steps / 3 - 1;
            for (int32_t i = 0; i < more; i++) {
                piece(SLOPE_SIDE, i * 3 + 2, turn, a, b);
                piece(SLOPE_STEP, i * 3 + 3, turn);
            }
            piece(SLOPE_END, more * 3 + 2, turn, a, b);
        } else if (kind == LADDER) piece(LADDER_TOP, 0, turn);
    } else if (kind == ONLY_EDGES) edge(in(self, CORNERS), 0, 0, 0);
    else if (kind < ITS_OWN_END) piece(OWN + (kind - FIRST_OF_ITS_OWN), 0, turn);
    if (has_floors) of(FLOORS, self);
    self[IS_TO_DO] = 0;
}

// ---- a track's two ends joined by looking for the pieces between them: begun, and a part of it done ----
struct Looked {   // a list: between its two ends, each with what it is of
    Looked *next, *before;
    void *its;
};
struct LookedList {
    Looked first, last;
    void made() { first = {&last, nullptr, nullptr}, last = {nullptr, &first, nullptr}; }
};
enum Ended : uint32_t { GOES_ON, NOT_FOUND = 2, MAY_NOT = 3, IS_JOINED = 4, TOO_LONG = 5 };
struct Waiting { int32_t more; void **all; int32_t room, many; };
struct TrackLook {
    uint32_t table, second_table;
    void *from;
    uint8_t is_back, unknown[3];
    void *to;
    uint32_t to_its_end;
    void *told, *told_with;
    float most_seconds;
    void *known;
    Waiting *waiting;
    uint32_t unknown_two;
    Point3 place;
    float nearest;
    Point3 way;
    float nearest_two;
    void *first, *now;
    uint8_t is_any_slope, unknown_three[3];
    float began;
    uint32_t ended;
    uint8_t is_turned_round, is_over, unknown_four[2];
    uint32_t tried;
    LookedList way_there, pieces;
    void *more;
    uint32_t last_of_all;
};
static_assert(__builtin_offsetof(TrackLook, place) == 0x30 && __builtin_offsetof(TrackLook, first) == 0x50 && __builtin_offsetof(TrackLook, began) == 0x5c && __builtin_offsetof(TrackLook, way_there) == 0x6c && __builtin_offsetof(TrackLook, pieces) == 0x84 &&
              __builtin_offsetof(TrackLook, last_of_all) == 0xa0);
enum : uint32_t { PIECES_OFFERED = 0x5e8480, PIECE_BEFORE = 0x5d4f10, WHOLE_TRACK = 0x5bffe0, FLAT_MADE = 0xbc51e0, SLOPE_OF = 0xbc54e0, TIME_NOW = 0xc1a8c0 };
Exact seconds_now() { return (Exact)(int64_t)called<uint64_t>(TIME_NOW) * at<float>(0xf3312c); }

// ---- 0x59fac0 ----
uint8_t __thiscall end_looked_for(TrackLook *self, float seconds) {
    g_repeats_zzzzzzzzzzc++;
    enum : uint32_t { WAY_FORGOTTEN = 0x59fa20, PIECES_ENDED = 0x59fa80, WAY_TO = 0x59f3f0, RIDE_OF = 0x5d4870, STANDS_AT = 0x59a100, PIECE_MADE = 0x59e600, HELD_BY = 0x59f020, HELD_SIZE = 0x28, HELD_LINK = 0x1c, KNOWN_ENDED = 0x59ed50 };
    enum : uint32_t { IS_END = 0x70, IS_TRIED = 0x71, FAR_OFF = 0x54 };
    const auto told = [self](LookedList *found, bool has_all) {
        self->is_over = 1;
        ask(self->told, 0, self->ended, found, self->told_with, has_all ? self->from : nullptr, has_all ? (uint32_t)self->is_back : 0u);
        return 0;
    };
    const auto forgotten = [self] { of(WAY_FORGOTTEN, self), of(PIECES_ENDED, self); };
    if (self->ended || !of(PIECE_BEFORE, self->from)) return told(nullptr, false);
    const float began = kept(seconds_now());
    bool is_last = false;
    do {
        const Exact now = seconds_now();
        if (self->most_seconds >= 0 && now - self->began > self->most_seconds) {
            self->ended = TOO_LONG;
            break;
        }
        if (is_last) {   // (the rest another time)
            of(WAY_FORGOTTEN, self);
            return 1;
        }
        if (now - began > seconds) is_last = true;
        self->tried++;
        forgotten();
        uint8_t *const best = (uint8_t *)self->now;
        best[IS_TRIED] = 1;
        tell(WAY_TO, self->now, &self->way_there, 0u);
        const bool is_there = ((uint8_t *)self->now)[IS_END];
        struct Style { int32_t which; uint32_t how, more; float most; };
        bool is_all = true;
        for (Looked *one = self->way_there.first.next; one && one->next; one = one->next) {   // each of them put down
            void *const track = self->from;
            const auto ride = [&] { return of<void *>(RIDE_OF, self->from); };
            Style style = {-1, 8, 2, -1.0f};
            uint8_t *made;
            if (is_there) {
                void *const stands = tell<void *>(STANDS_AT, ride(), 0u);
                made = tell<uint8_t *>(PIECE_MADE, of<void *>(RIDE_OF, track), track, 0u, (uint32_t)self->is_back, one->its, stands, &style, 1u, 1u, 0u, 0u, 1u, 0u, 0u, 1u);
            } else {
                const Point3 stands = *tell<const Point3 *>(STANDS_AT, ride(), 0u);
                made = tell<uint8_t *>(PIECE_MADE, ride(), self->from, 0u, (uint32_t)self->is_back, one->its, &stands, &style, 1u, 0u, 0u, 0u, 1u, 1u, 1u, (uint32_t)is_last);
            }
            if (!made) {
                is_all = false;
                break;
            }
            void *const room = memory(HELD_SIZE);
            uint8_t *const held = room ? tell<uint8_t *>(HELD_BY, room, 0u, made) : nullptr;
            Looked *const link = held ? (Looked *)(held + HELD_LINK) : nullptr, *const last = self->pieces.last.before;
            link->next = last->next, last->next->before = link;
            link->before = last, last->next = link;
        }
        if (is_there && is_all) {   // the way there, whole: it is given on
            forgotten();
            LookedList *const found = (LookedList *)memory(sizeof(LookedList));
            if (found) found->made();
            tell(WAY_TO, self->now, found, 1u);
            if (Waiting *const waiting = self->waiting) freed(waiting->all), destroyed(waiting);
            void *const known = self->known;
            self->waiting = nullptr;
            if (known) of(KNOWN_ENDED, known), destroyed(known);
            self->known = nullptr;
            return told(found, true);
        }
        if (is_there) {
            uint8_t *const its = (uint8_t *)self->now;
            its[IS_END] = 0;
            in<float>(its, FAR_OFF) = 999999.9f;
        } else if (is_all) {   // what may come after it
            uint8_t has_more;
            tell(PIECES_OFFERED, self->from, self, (uint32_t)self->is_back, &has_more, 1u, 0u, self->to, self->to_its_end, (uint32_t)self->is_turned_round, 0u, 0u, 1u, 0u, 1u);
        }
        Waiting &waiting = *self->waiting;
        self->now = nullptr;
        if (waiting.many) {
            self->now = waiting.all[0];
            for (int32_t i = 0; i < waiting.many - 1; i++) waiting.all[i] = waiting.all[i + 1];
            waiting.many--;
        }
    } while (self->now);
    if (!self->ended) self->ended = NOT_FOUND;
    forgotten();
    return told(nullptr, false);
}

// ---- 0x59f520 ----
TrackLook *__thiscall end_look_begun(TrackLook *self, void *from, uint8_t is_back, void *to, uint8_t is_to_last, void *more, float most_seconds, void *told, void *told_with, uint32_t is_whole) {
    g_repeats_zzzzzzzzzzc++;
    enum : uint32_t { TABLE = 0xf3dc6c, SECOND_TABLE = 0xf3dc70, LIST_MADE = 0xbe79b0, EACH = 0x59e840, LINE_END = 0x5beb30, STANDS = 0x5c07f0, FIRST_OF = 0x5d4fd0, LAST_OF = 0x5d5030, STYLE_OF = 0x59a2d0, END_OF = 0xbc9430, GROUP_OF = 0x5be0c0, TWIN = 0x5c6e30 };
    enum : uint32_t { MAY_JOIN = 0x5d5450, JOINED_TO = 0x5d4950, IS_LAST = 0xbc, SINK_TABLE = 0xf3f678, SINK_SECOND = 0xf3f67c, KIND_MADE = 0x59f270, KIND_SIZE = 0x90, AS_PART = 0x40, IS_TURNED = 0x190, SHAPE = 0x94, STYLE = 0x24 };
    typedef float Place[4][4];
    if (is_whole) self->second_table = SECOND_TABLE, self->last_of_all = 0;
    self->from = from, self->is_back = is_back, self->to = to;
    self->table = TABLE;
    self->told = told, self->told_with = told_with, self->most_seconds = most_seconds;
    void *const known = memory(0xc);
    if (known) tell(LIST_MADE, known, (uint32_t)EACH, 0u);
    self->known = known;
    Waiting *const waiting = (Waiting *)memory(sizeof(Waiting));
    if (waiting) *waiting = {0x100, nullptr, 0, 0};
    self->waiting = waiting;
    self->nearest = self->nearest_two = __FLT_MAX__;
    self->first = self->now = nullptr;
    self->is_any_slope = 0;
    self->began = kept(seconds_now());
    self->ended = GOES_ON, self->is_turned_round = self->is_over = 0, self->tried = 0;
    self->way_there.made(), self->pieces.made();
    self->more = more;

    const bool is_to_first = !is_to_last;
    self->to_its_end = is_to_first;
    Point3 rooms;
    Place place;
    const auto way_in = [](const float *stands) { return *(const Point3 *)(stands + 8); };
    self->place = *tell<const Point3 *>(LINE_END, self->to, &rooms, (uint32_t)is_to_first);
    self->way = way_in(tell<const float *>(STANDS, self->to, &place, (uint32_t)is_to_first));
    void *end = of<void *>(self->is_back ? LAST_OF : FIRST_OF, self->from);
    Point3 here;
    tell(LINE_END, end, &here, (uint32_t)self->is_back);
    const auto from_there = [&](float there, float its) { return (Exact)there - its; };
    if (from_there(here.y, self->place.y) * self->way.y + from_there(here.z, self->place.z) * self->way.z + from_there(here.x, self->place.x) * self->way.x < at<float>(0xf27090)) {
        const Point3 way = way_in(tell<const float *>(STANDS, end, &place, (uint32_t)self->is_back));
        // (each is behind the other: looked for from the other end)
        if (from_there(self->place.z, here.z) * way.z + from_there(self->place.y, here.y) * way.y + from_there(self->place.x, here.x) * way.x > 0) {
            void *const was_to = self->to;
            self->from = of<void *>(WHOLE_TRACK, was_to);
            self->to = end, end = was_to;
            self->place = here, self->way = way;
            const bool was_back = self->is_back;
            self->is_back = is_to_first, self->is_turned_round = 1, self->to_its_end = was_back;
        }
    }
    self->is_any_slope = 0;
    const auto is_sloped = [&place](void *piece, bool is_other_end) {
        uint8_t *const part = (uint8_t *)piece + AS_PART;
        void *const shape = ask<void *>(part, SHAPE);
        of(FLAT_MADE, &place);
        const uint8_t is_turned = ((uint8_t *)piece)[IS_TURNED];
        tell(END_OF, shape, ((uint32_t(__fastcall *)(uint32_t))STYLE_OF)(ask(part, STYLE)), (uint32_t)(uint8_t)(is_turned ^ is_other_end), (uint32_t)is_turned, &place, 0u);
        return of(SLOPE_OF, &place) != 0;
    };
    if (is_sloped(self->to, is_to_last)) self->is_any_slope = 1;
    if (!self->is_any_slope && is_sloped(end, !self->is_back)) self->is_any_slope = 1;

    const auto ended = [self](Ended how) {
        self->ended = how;
        return self;
    };
    const auto group = [](void *piece) { return of(GROUP_OF, piece); };
    const uint32_t its_group = group(end);
    if (its_group != group(self->to)) {   // (one of them has a twin, perhaps, where both would be of one)
        if (void *const twin = of<void *>(TWIN, self->to)) self->to = twin;
        else if (void *const its_twin = of<void *>(TWIN, end)) end = its_twin;
        else return ended(MAY_NOT);
    }
    if (self->to_its_end == (self->is_back ? 1u : 0u) && !of<uint8_t>(MAY_JOIN, self->is_turned_round ? self->from : of<void *>(WHOLE_TRACK, self->to))) return ended(MAY_NOT);
    void *const track = self->from;
    if (of<void *>(WHOLE_TRACK, self->to) == track && in(of<void *>(JOINED_TO, track), IS_LAST)) return ended(IS_JOINED);

    struct { uint32_t table, second; uint8_t is_any, unknown[3]; uint32_t which; } sink = {};
    sink.table = SINK_TABLE, sink.second = SINK_SECOND;   // (it only notes whether any is offered)
    const uint32_t is_from_end = self->to_its_end == 1;
    uint8_t has_more;
    tell(PIECES_OFFERED, of<void *>(WHOLE_TRACK, self->to), &sink, is_from_end, &has_more, 1u, 0u, end, (uint32_t)(self->is_back != 0), (uint32_t)!self->is_turned_round, 0u, 0u, 1u, 0u, 0u);
    if (!sink.is_any) return ended(NOT_FOUND);
    void *const room = memory(KIND_SIZE);
    self->first = room ? tell<void *>(KIND_MADE, room, of<void *>(FLAT_MADE, &place), 0u, 0u, 0u, &sink, 0u) : nullptr;   // (the place is not read from it)
    self->now = self->first;
    return self;
}

// ---- 0x476b40 ----
// A sound file played by the system's own player, what it plays caught on its way: as loud as it is, the cars may dance to it.
struct Beats {
    uint32_t table, unknown[3];
    Node link;   // (in the list of all)
    float seconds;
    uint32_t unknown_two, is_ready;
    void *graph, *filter, *controls, *sounds, *seeks, *events, *catcher;
    uint32_t unknown_three;
    uint8_t is_caught, is_heard, unknown_four[2];
    Block path;
    uint8_t is_on, unknown_five[7];
    uint32_t place[3], turn, unknown_six;
    uint8_t first_way, second_way, unknown_seven[2];
    float since;
    uint32_t may;
    void *hearer;
    uint32_t unknown_eight[3];
};
static_assert(__builtin_offsetof(Beats, link) == 0x10 && __builtin_offsetof(Beats, is_ready) == 0x24 && __builtin_offsetof(Beats, catcher) == 0x40 && __builtin_offsetof(Beats, path) == 0x4c && __builtin_offsetof(Beats, turn) == 0x64 &&
              __builtin_offsetof(Beats, hearer) == 0x78 && sizeof(Beats) == 0x88);
Beats *__thiscall beats_made(Beats *self, Block *path, uint8_t first_way, uint8_t second_way) {
    g_repeats_zzzzzzzzzzc++;
    enum : uint32_t { KEPT_AS = 0x4410c0, TABLE = 0xf2cf58, TURN = 0x12f0144, IS_ON = 0x12f0140, ALL = 0x10eca24, PLACED = 0x476830, PLACES = 0x10eca2c, PLACES_END = 0x10eca38, NUMBERS = 0x10f2f6c };
    enum : uint32_t { PLAYER = 0x10461e4, PLAYED_BY = 0x1044a94, CATCHER = 0x1044cd4, A_FILTER = 0x1044bf4, CATCHES = 0x1044df4, CONTROLS = 0x10451e4, SOUNDS = 0x10451a4, SEEKS = 0x1044b64, EVENTS = 0x10451d4, FILTER_NAME = 0xf2cf6c };
    enum : uint32_t { A_SOUND = 0x10468e4, ITS_KIND = 0x10463a4, ITS_FORM = 0x1045c04 };   // (what it is to catch)
    enum : uint32_t { ASKED = 0, RELEASE = 8, ADD_FILTER = 0xc, MAY_SEEK = 0xc, TAKES = 0x10, RUNS = 0x1c, PAUSES = 0x20, RENDERS = 0x34, LET_GO = 0x14 };
    const auto com = [](void *thing, uint32_t function, auto... a) { return ((int32_t(__stdcall *)(void *, decltype(a)...))(*(uint8_t *const **)thing)[function / 4])(thing, a...); };
    const auto made_as = [](uint32_t what, uint32_t where, uint32_t as, void **to) { return at<int32_t(__stdcall *)(uint32_t, void *, uint32_t, uint32_t, void **)>(0xf26438)(what, nullptr, where, as, to); };
    of(KEPT_AS, self);
    self->table = TABLE;
    self->link.value = self;
    self->seconds = 0, self->unknown_two = 0, self->is_ready = 0;
    self->graph = self->filter = self->controls = self->sounds = self->seeks = self->events = self->catcher = nullptr;
    self->unknown_three = 0, self->is_caught = self->is_heard = 0;
    self->path = *path;
    self->path->holders++;
    self->is_on = 0;
    self->turn = at(TURN) - 1, self->unknown_six = 1;
    self->first_way = first_way, self->second_way = second_way;
    self->may = 0, self->hearer = nullptr;
    for (uint32_t &one : self->unknown_eight) one = 0;

    const auto checked = [self, com](int32_t how) {   // (without what catches it, if that cannot be had)
        if (how >= 0) return;
        if (self->catcher) {
            self->is_caught = 0;
            com(self->catcher, RELEASE);
            self->catcher = nullptr;
        }
        if (self->hearer) ask(self->hearer, LET_GO, 1u);
        self->hearer = nullptr;
    };
    made_as(PLAYER, 3, PLAYED_BY, &self->graph);
    checked(made_as(CATCHER, 1, A_FILTER, &self->filter));
    checked(com(self->graph, ADD_FILTER, self->filter, (uint32_t)FILTER_NAME));
    void *catcher = nullptr;
    checked(com(self->filter, ASKED, (uint32_t)CATCHES, &catcher));
    self->catcher = catcher;
    struct { uint32_t sound[4], kind[4], unknown[3], form[4], more[3]; } taken = {};
    static_assert(sizeof taken == 0x48);
    for (uint32_t i = 0; i < 4; i++) taken.sound[i] = at<uint32_t[]>(A_SOUND)[i], taken.kind[i] = at<uint32_t[]>(ITS_KIND)[i], taken.form[i] = at<uint32_t[]>(ITS_FORM)[i];
    checked(com(catcher, TAKES, &taken));
    com(self->graph, ASKED, (uint32_t)CONTROLS, &self->controls);
    com(self->graph, ASKED, (uint32_t)SOUNDS, &self->sounds);
    com(self->graph, ASKED, (uint32_t)SEEKS, &self->seeks);
    com(self->graph, ASKED, (uint32_t)EVENTS, &self->events);
    if (self->graph && self->controls && self->sounds && self->seeks && self->events) self->is_ready = 1;

    const uint32_t length = (*path)->length;
    uint16_t *const wide = (uint16_t *)room_for_many(length * 2 + 2);
    at<int32_t(__stdcall *)(uint32_t, uint32_t, const char *, int32_t, uint16_t *, int32_t)>(0xf260c8)(0, 0, letters_of(*path), -1, wide, (int32_t)length + 1);
    if (com(self->graph, RENDERS, wide, (void *)nullptr) < 0) self->is_ready = 0;
    else {
        com(self->controls, RUNS);
        const float before = self->seconds;
        if (self->turn != at(TURN)) self->turn = at(TURN), self->seconds = 0, self->since = 0;
        self->seconds = (float)((Exact)before + self->seconds);
        com(self->controls, PAUSES);
    }
    freed(wide);
    self->is_on = at(IS_ON) != 0;
    Node *const last = at<Node *>(ALL);
    self->link.next = last->next, last->next->prev = &self->link;
    self->link.prev = last, last->next = &self->link;
    com(self->seeks, MAY_SEEK, &self->may);
    uint32_t place[3];
    tell(PLACED, (void *)PLACES, place, (uint32_t)PLACES, (uint32_t)PLACES_END, (uint32_t)PLACES_END, self);
    for (uint32_t i = 0; i < 3; i++) self->place[i] = place[i];
    ((uint32_t(__cdecl *)(uint32_t, uint32_t))0xdde54d)(at(NUMBERS), 0x30300);
    return self;
}

// ---- 0x8e3690 ----
// A square of the land made as high as the one that asks wants it, or as low, when it changes for it and nothing is in the way.
struct ReachedSquare { uint16_t unknown, height; uint8_t unknown_two, leans; };
struct Reaching {
    uint32_t unknown;
    int32_t left, right, front;
    uint32_t unknown_two;
    ReachedSquare *all;
    uint32_t unknown_three[2];
    uint32_t goes_up;
    uint8_t is_held_up;
    ReachedSquare &square(int32_t x, int32_t z) { return all[(right - left + 1) * (z - front) - left + x]; }
};
static_assert(sizeof(ReachedSquare) == 6 && __builtin_offsetof(Reaching, all) == 0x14 && __builtin_offsetof(Reaching, goes_up) == 0x20);
struct Cell {
    float heights[4];
    uint32_t unknown;
    const float *old;
};
void __thiscall square_reached(Reaching *self, int32_t x, int32_t z, uint32_t height_given, uint32_t leans_given) {
    g_repeats_zzzzzzzzzzc++;
    enum : uint32_t { WATERS = 0x436770, LAND = 0x40a090, GRID = 0x54, ACROSS = 4, ALONG = 5, CELLS = 0x24, FOUND = 0x8e33b0, LEAST_KEPT = 0x8e30c0, WATER_LEVELS = 0x93da00, LEANS = 0x10f0af4, DEEPEST = 0x10f0af0, MAY_CHANGE = 0x8fb1f0, OLD_KEPT = 0x41cd80, OLD = 0x10f0aa4 };
    enum : uint32_t { WATER_ACROSS = 0x58, SIDES = 0x5c, SIDES_SIZE = 0x30, SIDE_SIZE = 0x18, WHAT = 4, HOW = 0x14, ALONG_X = 5, ALONG_Z = 3 };
    uint8_t *const waters = called<uint8_t *>(WATERS);
    uint8_t *const land = called<uint8_t *>(LAND);
    made_known(land);
    uint8_t *const grid = in<uint8_t *>(land, GRID);
    if (x < 0 || x >= grid[ACROSS] || z < 0 || z >= grid[ALONG]) return;
    tell(FOUND, self, x, z);
    int16_t height = (int16_t)height_given;
    uint8_t leans = (uint8_t)leans_given;
    const auto is_lower = [&](const ReachedSquare &its) {   // (the game's own takes what it compares in registers)
        uint32_t function = LEAST_KEPT;
        __asm__ volatile("pushl %[other]\n\tcall *%%eax" : "+a"(function) : "c"(&leans), "D"(&height), "S"((uint32_t)its.height), [other] "d"((uint32_t)its.leans) : "memory", "cc");
        return (uint8_t)function != 0;
    };
    if (!is_lower(self->square(x, z))) return;
    float water[2];
    if (tell<uint8_t>(WATER_LEVELS, waters, x, z, &water[1], &water[0])) return;

    const auto cell = [&]() -> Cell & { return in<Cell *>(grid, CELLS)[z * grid[ACROSS] + x]; };
    const float level = height;
    float was[4], now[4], lowest = 1e6f;
    for (uint32_t k = 0; k < 4; k++) now[k] = kept((Exact)level + at<float[]>(LEANS)[leans >> k * 2 & 3]);
    bool is_changed = false;
    for (uint32_t k = 0; k < 4; k++) {
        const Cell &its = cell();
        was[k] = its.old ? its.old[k] : its.heights[k];
        if (self->goes_up == 1) {   // (never raised)
            if (was[k] > now[k]) is_changed = true;
            else now[k] = was[k];
        } else if (was[k] != now[k]) is_changed = true;
        if (was[k] < lowest) lowest = was[k];
    }
    if (!is_changed || (self->is_held_up && (Exact)level + at<float>(DEEPEST) < lowest)) return;

    // a side with water along it stays as it is: its own far sides are its neighbours' near ones
    const auto is_shore = [&](int32_t at_x, int32_t at_z, uint32_t side, uint32_t how) {
        uint8_t *const its = in<uint8_t *>(waters, SIDES) + ((uint8_t)at_z * waters[WATER_ACROSS] + (uint8_t)at_x) * SIDES_SIZE + side * SIDE_SIZE;
        return in(its, WHAT) && its[HOW] & how;
    };
    if (x > 0 && is_shore(x - 1, z, 1, ALONG_X)) return;
    if (x < grid[ACROSS] - 1 && is_shore(x + 1, z, 0, ALONG_X)) return;
    if (z > 0 && is_shore(x, z - 1, 1, ALONG_Z)) return;
    if (z < grid[ALONG] - 1 && is_shore(x, z + 1, 0, ALONG_Z)) return;
    if (!((uint8_t(__fastcall *)(uint32_t, uint32_t, const float *, const float *))MAY_CHANGE)((uint32_t)x, (uint32_t)z, was, now)) return;
    self->square(x, z).height = (uint16_t)height;
    self->square(x, z).leans = leans;
    for (uint32_t k = 0; k < 4; k++) {
        Cell &its = cell();
        if (!its.old) its.old = tell<const float *>(OLD_KEPT, (void *)OLD, &its);
        its.heights[k] = now[k];
    }
}

// ---- 0x9ae410 ----
// A list of pictures of things, in a window of its own: named after the kind of window it is in.
void *__thiscall picture_list_made(uint8_t *self, uint8_t *maker, Block *name, int32_t size) {
    g_repeats_zzzzzzzzzzc++;
    enum : uint32_t { OWN_MAKER = 0x1341418, NAME = 8, WINDOW_MADE = 0x6af7e0, NAME_OF = 0x41c740, HEARD_BY = 0xcd2b30, HEARD = 0x10ec9e8, NOTHING = 0xf264ad, TIMER_MADE = 0xcd7bb0, TIMER_SIZE = 0x1b0, NUMBER = 0x10f0d88, IS_MADE = 0x1400128, PART = 0xd4 };
    enum : uint32_t { ICON = 0xf29f04, PICTURES = 0x1303cfc, FOUND = 0xbd1620, FOUND_TABLE = 0xf29efc, PICTURE_MADE = 0xbfcf40, PICTURE_SIZE = 0x44, SCREENS = 0x13d0db8, NO_HANDLE = 0x805750, HANDLE_OF = 0x805700 };
    const auto named = [&](Block *its) { tell(WINDOW_MADE, self, maker ? maker : at<uint8_t *>(OWN_MAKER), its); };
    if (name) {   // (its kind's, and its own)
        {
            const char *const its_kind = in<const char *>(at<void *>(OWN_MAKER), NAME);
            const Text kind(its_kind ? wide_text(its_kind) : no_wide_text());
            Text with, whole_name;
            joined(kind.block, &with.block, ":");
            joined(with.block, &whole_name.block, *name);
            text_shared(*name, whole_name.block);
        }
        named(name);
    } else {
        Text own;
        named(tell<Block *>(NAME_OF, &own.block, at<void *>(OWN_MAKER)));
    }
    tell(HEARD_BY, self + PART, at(HEARD));
    static constexpr uint32_t TABLES[][2] = {{0, 0xf82b08}, {4, 0xf82af4}, {PART, 0xf82aec}};
    tables_set(self, TABLES);
    in(self, 0xdc) = 0;
    in<Block>(self, 0xe0) = wide_text((const char *)NOTHING);
    const auto refers_to_nothing = [self](uint32_t where, uint32_t table, bool is_of_all) {
        struct Ref { uint32_t words[5]; void *object; uint8_t is_known; } &its = in<Ref>(self, where);
        its.words[0] = 0xf26ae0, its.words[4] = (uint32_t)(uintptr_t)its.words;
        uint8_t *const handle = is_of_all ? called<uint8_t *>(NO_HANDLE) : of<uint8_t *>(HANDLE_OF, nullptr);
        in<uint8_t *>(its.words, 4) = handle;
        Node *const link = (Node *)&its.words[2], *const head = in<Node *>(handle, 0x20);
        link->next = head->next, head->next->prev = link;
        link->prev = head, head->next = link;
        its.words[0] = table, its.object = nullptr, its.is_known = 1;
    };
    refers_to_nothing(0xe4, 0xf36f6c, false);
    refers_to_nothing(0x100, 0xf82aac, false);
    refers_to_nothing(0x11c, 0xf82ab0, false);
    void *const timer = memory(TIMER_SIZE);
    in<void *>(self, 0x138) = timer ? of<void *>(TIMER_MADE, timer) : nullptr;
    in(self, 0x13c) = at(NUMBER)++;
    self[0x140] = 1, in(self, 0x144) = 0, in<float>(self, 0x14c) = 1.3f, self[0x154] = 0;
    refers_to_nothing(0x15c, 0xf308c0, true);
    refers_to_nothing(0x178, 0xf348b8, true);
    self[0x194] = 0;
    ::made_known(maker, (uint32_t)OWN_MAKER, (uint32_t)IS_MADE, (uint32_t)PART);
    in(self, 0x94) |= 0x18;

    const auto log_of = [](Exact its) {
        __asm__("fldln2; fxch; fyl2x" : "+t"(its));
        return its;
    };
    const Exact log_two = log_of(at<double>(0xf276f0));   // (the next power of two its pictures fit in)
    const float power = kept(log_of(size) / log_two);
    Exact rounded = power;
    __asm__("frndint" : "+t"(rounded));
    const int32_t levels = whole(kept(power > rounded ? rounded + 1 : rounded));
    void *const room = memory(PICTURE_SIZE);
    void *picture = nullptr;
    if (room) {
        Found icon;
        tell(FOUND, &icon, (uint32_t)ICON, (uint32_t)PICTURES);
        icon.room[0] = FOUND_TABLE;
        picture = tell<void *>(PICTURE_MADE, room, at<void *>(SCREENS), levels, levels, 0x20u, icon.its, 0x10u);
    }
    in<void *>(self, 0xdc) = picture;
    return self;
}

// ---- what the two below share: a text set in lines within a box ----
struct Font { uint8_t unknown[4]; float above, below; };
struct Box { float left, top, right, bottom; };
struct Line { int32_t from, many; float wide; };
struct LineList { Line *all; int32_t room; };
struct Writer { uint8_t unknown[8]; Font *font; uint8_t unknown_two[0x18]; float scale; };
static_assert(__builtin_offsetof(Writer, scale) == 0x24);
struct Spot { float x, y; };
enum Across : uint32_t { FROM_LEFT, IN_MIDDLE, FROM_RIGHT, LAST_IN_MIDDLE };   // (the last: one letter alone is in the middle)
enum Down : uint32_t { MIDDLE = 1, FROM_TOP, SPREAD };
LineList &all_lines() { return at<LineList>(0x12f860c); }
uint16_t letter_at(const Block &text, uint32_t i) { return i < text->length ? text->wide[i] : 0; }
const float *letter_drawn(uint16_t letter, Font *font) {   // (what it is drawn with: before it, and it with what is after)
    enum : uint32_t { LETTER = 0x78 };
    return ask<const float *>(at<void *>(SCREEN), LETTER, (uint32_t)letter, font, 1u);
}
Line &line_added(int32_t which) {
    enum : uint32_t { LONGER = 0x6918e0 };
    enum : int32_t { MORE = 0x10 };
    if (which >= all_lines().room) tell(LONGER, &all_lines(), which + MORE);
    return all_lines().all[which];
}
uint32_t line_ended(const Block *text, Font *font, float wide, float across, uint32_t from, Line &line) {   // (the game's own: where it starts and what it finds are in registers)
    uint32_t function = 0x691110;
    uint32_t next = from;
    __asm__ volatile("pushl %[across]\n\tpushl %[wide]\n\tpushl %%ecx\n\tpushl %%edx\n\tcall *%[function]" : "+a"(next), "+c"(font), "+d"(text) : [function] "m"(function), [across] "m"(across), [wide] "m"(wide), "D"(&line.many), "S"(&line.wide) : "memory", "cc", "st");
    return next;
}
int32_t lines_set(const Block *text, Font *font, float wide, float across) {
    int32_t many = 0;
    for (uint32_t from = 0; from < (*text)->length;) {
        Line &line = line_added(many);
        line.from = (int32_t)from;
        const uint32_t next = line_ended(text, font, wide, across, from, line);
        if (next == from) break;   // (no room for a single letter)
        many++;
        from = next;
    }
    return many;
}

// ---- 0x692950 ----
// Which letter of a text in a box is at a place.
int32_t __thiscall letter_under(const Writer *self, const Spot *spot, const Box *box, const Block *text, Font *font_given, float scale_given, float across_given, uint32_t across_as, uint32_t down_as, uint8_t is_in_lines) {
    g_repeats_zzzzzzzzzzc++;
    Font *const font = font_given ? font_given : self->font;
    const float scale = scale_given > 0 ? scale_given : self->scale, across = across_given > 0 ? across_given : self->scale;
    int32_t many = lines_set(text, font, is_in_lines ? kept((Exact)box->right - box->left) : 0, across_given);
    const uint32_t length = (*text)->length;
    if (length && (*text)->wide[length - 1] == '\n') {
        Line &line = line_added(many++);
        line.from = (int32_t)length, line.many = 0, line.wide = 0;
    }
    const float high = kept(((Exact)font->below + font->above) * scale);
    float between = 0;
    Exact y = box->bottom;
    const int32_t at_least = many ? many : 1;
    if (down_as == FROM_TOP) y = (Exact)at_least * high + box->top;
    else if (down_as == MIDDLE || (down_as == SPREAD && many <= 1)) y = y - (((Exact)box->bottom - box->top) - (Exact)at_least * high) * 0.5f;
    else if (down_as == SPREAD) between = kept((((Exact)box->bottom - box->top) - (Exact)many * high) / (many - 1));
    const Line *const lines = all_lines().all;
    for (int32_t i = 0; i < many; i++) {
        const Line line = lines[i];
        float x = box->left;
        if (across_as == FROM_RIGHT) x = kept((Exact)box->right - line.wide);
        else if (across_as == IN_MIDDLE || (across_as == LAST_IN_MIDDLE && line.many <= 1)) x = kept((((Exact)box->right - box->left) - line.wide) * 0.5f + x);
        if (y < spot->y) return line.from;
        if (y - high <= spot->y) {
            int32_t found = line.from;
            for (int32_t k = 0; k < line.many; k++) {
                const float *const drawn = letter_drawn(letter_at(*text, (uint32_t)(line.from + k)), font_given);
                if (!drawn) continue;
                const Exact starts = (Exact)across * drawn[0] + x;
                if (starts >= spot->x) break;
                x = kept((Exact)across * drawn[1] + starts);
                found++;
            }
            return found;
        }
        y = y - ((Exact)between + high);
    }
    return many ? all_lines().all[many - 1].from + all_lines().all[many - 1].many : 0;
}

// ---- 0x692cf0 ----
// Where a letter of a text in a box is: its left and its top.
void __thiscall letter_place(const Writer *self, Spot *spot, int32_t letter, const Box *box, const Block *text, Font *font_given, float scale_given, float across_given, uint32_t across_as, uint32_t down_as, uint8_t is_in_lines) {
    g_repeats_zzzzzzzzzzc++;
    Font *const font = font_given ? font_given : self->font;
    const float scale = scale_given > 0 ? scale_given : self->scale, across = across_given > 0 ? across_given : self->scale;
    int32_t which = letter < 0 ? 0 : letter;
    int32_t many = lines_set(text, font, is_in_lines ? kept((Exact)box->right - box->left) : 0, across_given);
    if (!many || (letter && (uint32_t)(letter - 1) < (*text)->length && (*text)->wide[letter - 1] == '\n')) line_added(many++) = {0, 0, 0};
    const float high = kept(((Exact)font->below + font->above) * scale);
    float between = 0, y = box->bottom;
    if (down_as == FROM_TOP) y = kept((Exact)many * high + box->top);
    else if (down_as == MIDDLE || (down_as == SPREAD && many <= 1)) y = kept(y - (((Exact)box->bottom - box->top) - (Exact)many * high) * 0.5f);
    else if (down_as == SPREAD) between = kept((((Exact)box->bottom - box->top) - (Exact)many * high) / (many - 1));
    for (int32_t i = 0; i < many; i++, y = kept(y - ((Exact)between + high))) {
        const Line line = all_lines().all[i];
        const int32_t end = line.from + line.many;
        if (i < many - 1) {
            if (which > end) continue;
        } else if (which >= end) which = end;
        float x = box->left;
        Exact right = box->right;
        if (across_as == FROM_LEFT) right = (Exact)line.wide + box->left;
        else if (across_as == FROM_RIGHT) x = kept((Exact)box->right - line.wide);
        else if (across_as == IN_MIDDLE || (across_as == LAST_IN_MIDDLE && line.many <= 1)) {
            x = kept((((Exact)box->right - box->left) - line.wide) * 0.5f + x);
            right = (Exact)line.wide + x;
        }
        const auto found = [&](Exact where) { spot->x = (float)where, spot->y = (float)((Exact)y - high); };
        if (which == end) return found(right);
        int32_t at_letter = line.from;
        for (int32_t k = 0; k < line.many; k++) {
            if (which <= at_letter) return found(x);
            const float *const drawn = letter_drawn(letter_at(*text, (uint32_t)(line.from + k)), font_given);
            if (!drawn) continue;
            at_letter++;
            x = kept(((Exact)across * drawn[0] + x) + (Exact)across * drawn[1]);
        }
    }
    memcpy(spot, box, sizeof *spot);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x856d00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x8b, 0x55};
REWRITE("RepeatsZZZZZZZZZZC::DrawnTogether", 0x856d00, first_0x856d00, (&drawn_together), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x8583e0[] = {0x83, 0xec, 0x20, 0x53, 0x8b, 0x5c, 0x24, 0x28, 0x8b, 0x4b, 0x4c, 0x81, 0xf9, 0x00};
REWRITE("RepeatsZZZZZZZZZZC::GatheredDrawn", 0x8583e0, first_0x8583e0, (&gathered_drawn), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0xaba180[] = {0x83, 0xec, 0x30, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0x8d, 0xa4, 0x24, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZZC::TilePiecesMade", 0xaba180, first_0xaba180, (&tile_pieces_made), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x59fac0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x16, 0x27, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZC::EndLookedFor", 0x59fac0, first_0x59fac0, (&end_looked_for), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x59f520[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xec, 0x26, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZC::EndLookBegun", 0x59f520, first_0x59f520, (&end_look_begun), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x476b40[] = {0x6a, 0xff, 0x68, 0xce, 0xd3, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZC::BeatsMade", 0x476b40, first_0x476b40, (&beats_made), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x8e3690[] = {0x83, 0xec, 0x3c, 0x55, 0x56, 0x8b, 0xe9, 0xe8, 0xd4, 0x30, 0xb5, 0xff, 0x89, 0x44};
REWRITE("RepeatsZZZZZZZZZZC::SquareReached", 0x8e3690, first_0x8e3690, (&square_reached), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x9ae410[] = {0x6a, 0xff, 0x68, 0x48, 0x1b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZC::PictureListMade", 0x9ae410, first_0x9ae410, (&picture_list_made), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x692950[] = {0x83, 0xec, 0x1c, 0x8b, 0x44, 0x24, 0x2c, 0x85, 0xc0, 0x53, 0x55, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZZC::LetterUnder", 0x692950, first_0x692950, (&letter_under), &g_repeats_zzzzzzzzzzc);
static const uint8_t first_0x692cf0[] = {0x83, 0xec, 0x20, 0x8b, 0x44, 0x24, 0x34, 0x53, 0x55, 0x56, 0x33, 0xed, 0x3b, 0xc5};
REWRITE("RepeatsZZZZZZZZZZC::LetterPlace", 0x692cf0, first_0x692cf0, (&letter_place), &g_repeats_zzzzzzzzzzc);
