// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a guest in a pool does
// next, and the way to somewhere over paths.
#include "exact_math.h"
#include "in_place_call.h"
#include "repeats.h"
#include <stddef.h>

namespace {

volatile long g_repeats_v;

Exact chance() { return ((Exact(__cdecl *)())0x475180)(); }
struct Timed {   // the time from here to the end of the block counted under a name
    void *timer;
    explicit Timed(uint32_t which) { tell(0x436490, this, which); }
    ~Timed() { of(0x4364d0, this); }
};
uint8_t *own_part(uint8_t *object, const uint32_t &id) {   // the part an object has by that id, asked of its class
    const ClassInterfaces *const its_class = ask<const ClassInterfaces *>(object, 4);
    if (!its_class || (int32_t)id >= its_class->count || !its_class->by_id[id]) return nullptr;
    return object + its_class->by_id[id]->offset;
}

// ---- in a pool ---------------------------------------------------------------------------------------------------------------------
// A bather is where some pools are, and wants twelve things more or less; the more often one was done, the less it counts. One is drawn
// (a full or dirty pool may have it be leaving), and an action made for it, with what it is done at watched. When nothing comes of it
// they wander about instead.
struct Where {   // a place in a pool
    uint32_t table, reference[7];
    uint8_t is_shallow, side;
    ~Where() {
        table = 0xf70de0;
        of(0x40f730, reference);
    }
    uint8_t *section() { return of<uint8_t *>(0xac5fa0, this); }
};
static_assert(sizeof(Where) == 0x24);
struct Plan {   // what an action is made from, by kind (its table)
    uint32_t table;
    uint8_t is_begun = 0;
    int32_t slot = -1;
    uint8_t is_done = 0;
    uint32_t most, unknown, looked_at = 0;
    void *found = nullptr;   // (or, of those that go nowhere in particular, a small number)
    uint32_t detail = 0;
    Plan(uint32_t kind, uint32_t how_many) : table(kind), most(how_many) {}
};
static_assert(offsetof(Plan, found) == 0x1c && sizeof(Plan) == 0x24);

struct Bather {
    enum : uint32_t { STEP = 0x194, TIME_LEFT = 0x1a4, GOAL = 0x1bc, ACTION = 0x208, STAYS = 0x224, ENERGY = 0x228, TIMES_DONE = 0x240, PLACE_AT = 0x2b8, PLACE = 0x80 };
    enum : uint32_t { WANDERS = 1, GOES = 2, QUEUES = 3, PLAYS = 7 };   // (steps)
    enum : uint32_t { DISLIKES_IT = 0xb3, HAS_ENOUGH = 0xb4, IS_FULL = 0xc1, IS_MUCH_TOO_FULL = 0xc2 };   // (thoughts)
    enum Aim : int32_t { SWIM, SLIDE, LEAVE, LIE, JUMP, DIVE, SIT, STAND, PLAY, FLOAT_ABOUT, OTHER_POOL, WADE, AIMS };
    uint8_t *self, *pools = nullptr;
    Where where;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    struct Place { float x, y, z; };
    Place place() const { return its<Place>(PLACE); }
    explicit Bather(uint8_t *bather) : self(bather) {
        of(0x7a9550, self + ACTION);
        const Place at = place();
        tell(0xac6870, &where, &at);
        if (where.section()) pools = tell<uint8_t *>(0xaa0250, ::at<void *>(0x13cdfe4), field(where.section(), 0x13c));
    }
    uint8_t *as_guest() const { return of<uint8_t *>(0x4712b0, self); }
    bool can(Aim what) const { return tell<uint8_t>(0xa8ab50, pools, (uint32_t)what) != 0; }
    bool may(Aim what) const { return ask<uint8_t>(self, 0xf0, (uint32_t)what) != 0; }
    void thinks(uint32_t what) const {   // (of these pools, and of nothing else)
        struct Thought { uint32_t what; uint8_t *of; } thought = {what, pools};
        const auto told = [](uint8_t *area, void *context) {
            const Thought &it = *(const Thought *)context;
            uint32_t *const words = (uint32_t *)area;
            in_place::reference_null(words + 6);
            in_place::reference_to(words + 1, it.of);
            words[0] = it.what;
        };
        call_in_place(field<uint32_t>(*(void **)self, 0xe0), self, 0x2c, told, &thought);
    }
    void begins(void *action) const {
        uint32_t reference[7];
        tell(0x7a94f0, reference, action);
        tell(0x7a8670, self + ACTION, reference);
        of(0x40f730, reference);
    }
    bool has_action() const { return kept_part<0x13ce41c>(self + ACTION + 4) != nullptr; }
    void gives_up() const { of(0x7a9550, self + ACTION); }
    template <class P> void *made(P &plan) { return tell<void *>(0xaabc60, &plan, &where, ask(self, 0x144)); }
    void watches(void *what) const {
        forget(self + GOAL);
        refer(self + GOAL, of<uint8_t *>(0x805700, what));
    }
    void watches_nothing() const {
        forget(self + GOAL);
        refer(self + GOAL, singleton<uint8_t *>(0x805750));
    }

    int32_t thought_over() const;
    int32_t chosen() const;
    void slides();
    void leaves();
    void goes_to(uint32_t kind, uint32_t detail, uint32_t first_free, uint32_t taken);
    bool plays();
    void goes_about(uint32_t timer, uint32_t kind, uint32_t most);
    void goes_to_other_pool();
    bool does(int32_t what);
};

int32_t Bather::chosen() const {   // what is wanted most is likeliest
    float wants[AIMS];
    ask(self, 0xe8, wants);
    int32_t what = SWIM;
    float all = 0;
    for (int32_t i = 0; i < AIMS; i++) {
        const float much = kept(wants[i] / ((Exact)its<int32_t>(TIMES_DONE + i * 4) + 1.0f));
        if (!may((Aim)i) || !can((Aim)i)) continue;
        all = kept((Exact)much + all);
        if (chance() * all < much) what = i;
    }
    if (its<int32_t>(TIMES_DONE + LIE * 4) < 1 && may(LIE) && can(LIE) && chance() < 0.5f) what = LIE;
    if (its<float>(ENERGY) <= 0) what = LEAVE;
    if (!of<uint8_t>(0xa8a150, pools)) what = LEAVE;
    return what;
}
int32_t Bather::thought_over() const {   // unless there are too many here, or their group goes elsewhere
    int32_t what = chosen();
    const int32_t crowd = ((int32_t(__stdcall *)(float))0xa883a0)(kept(field<float>(pools, 0x50) / (Exact)field<int32_t>(pools, 0x6c)));
    if (crowd >= 2) {
        if (own_part(self, at(0x1306c7c))) thinks(crowd >= 4 ? IS_MUCH_TOO_FULL : IS_FULL);
        const float ENOUGH[] = {0.001f, 0.01f, 0.1f, 0.3f};
        float has_enough = crowd < 6 ? ENOUGH[crowd - 2] : 0;
        if (!its<uint8_t>(STAYS)) has_enough = kept((Exact)has_enough * 0.1f);
        if (chance() < has_enough) {
            what = LEAVE;
            thinks(HAS_ENOUGH);
            if (uint8_t *const guest = own_part(self, at(MEMBER))) tell(0x759690, guest, -0.3f, 0u);
        }
    }
    if (own_part(self, at(MEMBER))) {
        uint8_t *const group = of<uint8_t *>(0x758b10, own_part(self, at(MEMBER)));
        if (group && part_of(group + 0x1e4, 0x13cde74)) return LEAVE;
    }
    if (what != LEAVE) {
        const float BY_CROWD[] = {0.02f, 0.01f, -0.02f};
        const float dislikes = kept(ask<Exact>(pools + 0x44, 4) * 0.02f + (crowd >= 0 && crowd < 3 ? BY_CROWD[crowd] : -1.0f));
        if (chance() < dislikes) thinks(DISLIKES_IT);
    }
    return what;
}
void Bather::slides() {
    const Timed timed(0x1307f00);
    uint8_t *const guest = as_guest();
    if (!guest) return;
    void *&finder = at<void *>(0x1306554);
    if (!finder) {
        void *const room = memory(1);
        finder = room ? of<void *>(0x76dff0, room) : nullptr;
    }
    void *found = nullptr;
    uint32_t &its_place = its(PLACE_AT);
    if (!tell<uint8_t>(0x76f560, finder, guest + 0x400, pools, &found, &its_place, ask(self, 0x144))) return;
    uint32_t plan[16];
    tell(0xaa9ab0, plan, 1000u, 1.5f, found, its_place);
    begins(made(plan));
    if (has_action() && ask<uint8_t>(found, 0x70, its_place, 0u)) {
        watches(found);
        its(STEP) = QUEUES;
    } else gives_up();
}
void Bather::leaves() {
    const Timed timed(0x1309a68);
    if (!can(LEAVE)) return;
    uint8_t *const group = as_guest() ? of<uint8_t *>(0x758b10, as_guest()) : nullptr;
    Plan plan(0xf71c0c, 500);
    if (group)
        if (void *const headed_for = field<void *>(field<void *>(group, 0x1e4), 0xc)) plan.detail = of(0x49ac80, headed_for);
    begins(made(plan));
    watches(plan.found);
    its(STEP) = GOES;
    if (group)
        if (void *const exit = field<void *>(its<void *>(GOAL + 4), 0xc)) tell(0x7c7d60, group, exit);
}
void Bather::goes_to(uint32_t kind, uint32_t detail, uint32_t first_free, uint32_t taken) {   // a place at something, the first one free
    const Timed timed(0x1309700);
    Plan plan(kind, at(0x10efc7c));
    plan.detail = detail;
    begins(made(plan));
    if (!plan.found) return;
    const int32_t free = of<int32_t>(first_free, plan.found);
    its<int32_t>(PLACE_AT) = free;
    if (free < 0) return gives_up();
    tell(taken, plan.found, free, self);
    watches(plan.found);
    its(STEP) = GOES;
}
bool Bather::plays() {   // with one of those near
    {
        const Timed timed(0x1308940);
        const Place here = place();
        if (!at(0x1306cd0))
            if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
        struct { uint32_t table, still_to_visit[64], how_many; void *found; uint8_t *who; } looks_for;
        looks_for.table = 0xf71cb8, looks_for.how_many = 0, looks_for.found = nullptr, looks_for.who = self;
        tell(0x7bb470, at<void *>(0x1306cd0), &here, 2.0f, &looks_for);
        if (looks_for.found) {
            watches(looks_for.found);
            its(STEP) = PLAYS;
            its<float>(TIME_LEFT) = -1;
        }
    }
    return its(STEP) == PLAYS;
}
void Bather::goes_about(uint32_t timer, uint32_t kind, uint32_t most) {
    const Timed timed(timer);
    Plan plan(kind, most);
    field<float>(&plan, offsetof(Plan, found)) = 0.01f;
    begins(made(plan));
    watches_nothing();
    its(STEP) = GOES;
}
void Bather::goes_to_other_pool() {
    const Timed timed(0x13085d8);
    Where there;
    tell(0xac6810, &there, of(0xaaeab0, field<void *>(where.section(), 0x13c)), 4u);
    uint32_t plan[24];
    const auto told = [](uint8_t *area, void *context) {
        uint32_t *const words = (uint32_t *)area;
        words[0] = 1000;
        tell(0x7cd120, words + 1, context);
        *(float *)(words + 10) = 1.5f;
    };
    call_in_place(0x7d4190, plan, 0x2c, told, &there);
    begins(tell<void *>(0xaabd40, plan, &where, ask(self, 0x144)));
    watches_nothing();
    its(STEP) = GOES;
    of(0x7cd180, plan);
}
bool Bather::does(int32_t what) {   // (true when nothing more is to be done about it)
    const uint32_t LOUNGERS = 0xf71c34, BOARDS = 0xf71c48;
    switch (what) {
    case SWIM: goes_about(0x1309398, 0xf71bf8, at(0x10efc7c)); break;
    case SLIDE: slides(); break;
    case LEAVE: leaves(); break;
    case LIE: goes_to(LOUNGERS, 3, 0xa97380, 0xa97860); break;
    case SIT: goes_to(LOUNGERS, 1, 0xa97380, 0xa97860); break;
    case STAND: goes_to(LOUNGERS, 4, 0xa97380, 0xa97860); break;
    case JUMP: goes_to(BOARDS, 3, 0xaaea80, 0xab3a80); break;
    case DIVE: goes_to(BOARDS, 4, 0xaaea80, 0xab3a80); break;
    case PLAY: return plays();
    case FLOAT_ABOUT: goes_about(0x1308268, 0xf71c5c, 15); break;
    case OTHER_POOL: goes_to_other_pool(); break;
    case WADE: goes_about(0x1309028, 0xf71c70, 15); break;
    }
    return false;
}
void __fastcall next_done(uint8_t *self) {
    g_repeats_v++;
    const Timed timed(0x1308ca8);
    Bather bather(self);
    if (!bather.where.section() || !bather.pools) {   // (not in a pool)
        tell(0x7cd220, self, 2u, 0u);
        bather.its<uint8_t>(Bather::STAYS) = 0;
        return;
    }
    for (int tries = 0; tries < 2; tries++) {
        int32_t what = Bather::SWIM;
        if (!tries) {
            what = bather.thought_over();
            bather.its(Bather::TIMES_DONE + what * 4)++;
        }
        if (bather.does(what)) return;
        if (bather.has_action()) {
            uint8_t *const action = kept_part<0x13ce41c>(self + Bather::ACTION + 4);
            field(action, 0x4c) = 0;
            field(action, 0x50) = 1;
            return;
        }
        bather.its(Bather::STEP) = Bather::WANDERS;
        bather.its<float>(Bather::TIME_LEFT) = 1;
    }
}

// ---- the way there -----------------------------------------------------------------------------------------------------------------
// The cheapest way over cells and pieces of path (and through rides), A* fashion: steps taken so far, the cheapest still open first
// from a heap. What was reached in this search is marked with its number, by the side it was entered from, with the step that did it;
// a cheaper step takes the place of an older one, which is closed.
struct Cell { uint8_t x, y; };
struct Step {
    enum : uint8_t { CLOSED = 1, KIND = 6, ON_CELL = 0, ON_PATH = 2, IN_QUEUE = 4, IN_RIDE = 6 };
    union {
        void *what;
        Cell cell;
    };
    int32_t from;
    float cost;
    uint16_t length;
    uint8_t side, flags;
    int32_t waited;
    uint8_t kind() const { return flags & KIND; }
    bool is_ride() const { return kind() == IN_QUEUE || kind() == IN_RIDE; }
};
static_assert(sizeof(Step) == 0x14);
struct Steps {
    int32_t grows_by;
    Step *all;
    int32_t room, count;
    int32_t *heap;
    int32_t heap_room, open;

    float cost(int32_t i) const { return all[i].cost; }
    void clear() {
        count = 0;
        if (heap_room < 0) {
            if (heap) ((void(__cdecl *)(void *))0xbce010)(heap);
            heap = nullptr, heap_room = 0;
        }
        open = 0;
    }
    int32_t add(const Step &step) {
        if (count >= room && count + grows_by > room) tell(0x7e5400, &all, count + grows_by);
        const int32_t which = count++;
        all[which] = step;
        int32_t at = open++;
        if (at + 1 > heap_room) tell(0x417c20, &heap, at + 1);
        for (; at > 0; at = (at - 1) >> 1) {   // up past all that cost more
            const int32_t above = heap[(at - 1) >> 1];
            if (!(cost(which) < cost(above))) break;
            heap[at] = above;
        }
        heap[at] = which;
        return which;
    }
    int32_t cheapest() {   // the next open one, closed now; -1: none
        while (open) {
            const int32_t first = heap[0];
            if (--open) {
                heap[0] = heap[open];
                settled();
            }
            if (all[first].flags & Step::CLOSED) continue;
            all[first].flags |= Step::CLOSED;
            return first;
        }
        return -1;
    }
    void settled() {   // the first of the heap down past all that cost less
        const int32_t moved = heap[0];
        int32_t at = 0;
        for (int32_t below = 1; below < open; below = at * 2 + 1) {
            if (below + 1 < open && !(cost(heap[below]) < cost(heap[below + 1]))) below++;
            if (!(cost(heap[below]) < cost(moved))) break;
            heap[at] = heap[below];
            at = below;
        }
        heap[at] = moved;
    }
};
static_assert(sizeof(Steps) == 0x1c);

uint8_t *the_ground() {   // its grid
    uint8_t *&its = at<uint8_t *>(0x1311650);
    const auto activated = [](uint8_t *object) {
        if (!(object[0x2c] & 1)) of(0x800860, object);
    };
    if (!its) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        activated(its);
        tell(0x8d41b0, its, 0x5au, 0x5au);
    }
    uint8_t *const ground = its;
    activated(ground);
    return field<uint8_t *>(ground, 0x54);
}
struct Search {
    Steps *steps;
    uint32_t number;   // (of the search: what marks are told by)
    struct Marks { uint32_t reached[8]; int32_t by[8]; } *cells;
    struct Mark { uint32_t *reached; int32_t *by; };

    uint8_t *begun() {
        uint8_t *&paths = at<uint8_t *>(0x130625c);
        if (!paths) {
            void *const room = memory(0xd0);
            paths = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
            if (!(paths[0x2c] & 1)) of(0x800860, paths);
        }
        uint8_t *const grid = the_ground();
        tell(0x7e51f0, this, grid);
        number++;
        return grid;
    }
    Mark on_cell(const uint8_t *grid, Cell cell, uint32_t side) const {
        Marks &its = cells[grid[4] * cell.y + cell.x];
        return {&its.reached[side], &its.by[side]};
    }
    static Mark on_path(void *piece, uint32_t side) { return {&field(piece, 0x40 + side * 4), &field<int32_t>(piece, 0x50 + side * 4)}; }
    static Mark in_ride(void *ride, uint32_t side) {
        uint32_t *const reached = (uint32_t *)(tell<uint8_t *>(0x532e30, ride, side) + 0xd8);
        return {reached, (int32_t *)(tell<uint8_t *>(0x532e30, ride, side) + 0xdc)};
    }
    void starts(const uint8_t *grid, const void *where, bool is_on_path, uint8_t side) {
        Step first;
        first.from = -1, first.cost = 0, first.length = 0, first.side = side, first.waited = 0;
        first.flags = is_on_path ? Step::ON_PATH : Step::ON_CELL;
        if (is_on_path) first.what = *(void *const *)where;
        else first.cell = *(const Cell *)where;
        const Mark mark = is_on_path ? on_path(first.what, side) : on_cell(grid, first.cell, side);
        *mark.reached = number;
        steps->clear();
        *mark.by = steps->add(first);
    }
    // where a step to that side leads, if anywhere, and what it is reached as
    struct Next {
        union {
            void *what;
            Cell cell;
        };
        uint8_t is_on_cell, is_in_ride, side;
        bool found(Step &step, const uint8_t *grid, const void *goal, uint32_t who, uint32_t how) {
            return tell<uint8_t>(0x7e55d0, &step, &what, &is_on_cell, &is_in_ride, &side, grid, 0u, goal, who, how) != 0;
        }
    };
    void reached(const Mark &mark, int32_t from, Next &next, uint32_t side, float cost) {
        const auto made = [&] {
            Step step;
            tell(0x7e5520, &step, from, &steps->all[from], side, cost, &next.what, (uint32_t)next.is_on_cell, (uint32_t)next.is_in_ride);
            return step;
        };
        if (*mark.reached != number) {
            *mark.reached = number;
            *mark.by = steps->add(made());
            return;
        }
        const int32_t before = *mark.by;
        if (!(steps->cost(before) > (Exact)cost + steps->cost(from))) return;
        const Step better = made();
        if (before >= 0) steps->all[before].flags |= Step::CLOSED;
        *mark.by = steps->add(better);
    }
    static Exact by_turn(const Step &step, uint32_t side) { return at<float>(0xf733f8 + (step.side + side * 8) * 4); }   // (longer aslant)
};

struct Goal {   // what is looked for: from a piece of path or a cell to another
    enum : uint8_t { PATH_TO_PATH, PATH_TO_CELL, CELL_TO_PATH, CELL_TO_CELL, CELL_TO_CELL_ASLANT };
    union { void *from; Cell from_cell; };
    void *to;
    uint8_t kind, side, to_side, unknown;
    uint16_t longest;
};
uint32_t __fastcall way_found(Search *self, void *, const Goal *goal, int32_t *found, const void *avoided, float each, float by_length, uint8_t through_rides, uint32_t who, uint32_t how) {
    g_repeats_v++;
    const Timed timed(0x1309e28);
    if (goal->kind == Goal::PATH_TO_PATH ? !goal->from || !goal->to : goal->kind == Goal::PATH_TO_CELL ? !goal->from : goal->kind == Goal::CELL_TO_PATH && !goal->to) return 0;
    for (uint32_t i = 0; i < 6; i++) at(0x10f05f0 + i * 4) = ((const uint32_t *)goal)[i];
    const uint8_t *const grid = self->begun();
    self->starts(grid, goal, goal->kind < Goal::CELL_TO_PATH || goal->kind > Goal::CELL_TO_CELL_ASLANT, goal->side);
    Steps &steps = *self->steps;
    for (int32_t i = steps.cheapest(); i >= 0; i = steps.cheapest()) {
        if (tell<uint8_t>(0x7e5050, &steps.all[i], goal)) {
            *found = i;
            return 1;
        }
        const Step &step = steps.all[i];
        if (step.length >= goal->longest) return 0;
        uint8_t sides = goal->kind == Goal::CELL_TO_CELL_ASLANT ? 8 : 4;
        if (step.kind() == Step::IN_QUEUE) sides = ask<uint8_t>(step.what, 0x138);
        else if (step.kind() == Step::IN_RIDE) sides = 4;
        bool is_open[4] = {};   // (aslant only where both sides next to it are)
        for (uint8_t side = 0; side < sides; side++) {
            Step &from = steps.all[i];
            if (!from.is_ride() && side >= 4 && side < 8 && !(is_open[side < 6 ? 3 : 2] && is_open[side & 1])) continue;
            Search::Next next;
            next.is_on_cell = goal->kind != Goal::PATH_TO_PATH, next.is_in_ride = through_rides, next.side = side;
            if (!next.found(from, grid, avoided, who, how)) continue;
            float cost = 100;
            if (from.kind() == Step::IN_RIDE) cost = each;
            else if (from.kind() != Step::IN_QUEUE) cost = kept(by_length * Search::by_turn(from, side) + each);
            else if (!(uint8_t)how) cost = kept(tell<Exact>(0x5317c0, from.what, (uint32_t)from.side) + 100.0f);
            const Search::Mark mark = next.is_on_cell ? self->on_cell(grid, next.cell, next.side) : next.is_in_ride ? Search::in_ride(next.what, next.side) : Search::on_path(next.what, next.side);
            self->reached(mark, i, next, next.side, cost);
            if (!steps.all[i].is_ride() && side < 4) is_open[side] = true;
        }
    }
    return 0;
}
// the nearest thing that will do, and the way there given
void *__fastcall nearest_found(Search *self, void *, void *const *from, uint8_t is_on_path, uint32_t from_side, void *looked_for, float each, float by_length, int32_t longest, void *way) {
    g_repeats_v++;
    const Timed timed(0x130a508);
    const uint8_t *const grid = self->begun();
    self->starts(grid, from, is_on_path != 0, (uint8_t)from_side);
    Steps &steps = *self->steps;
    for (int32_t i = steps.cheapest(); i >= 0; i = steps.cheapest()) {
        const Step &step = steps.all[i];
        if (step.kind() && ask<uint8_t>(looked_for, 0, step.what)) {
            void *const found = step.what;
            if (way) tell(0x7e6a40, self, way, i, 0u);
            return found;
        }
        if (step.length > longest) return nullptr;
        for (uint8_t side = 0; side < 4; side++) {
            Step &at = steps.all[i];
            Search::Next next;
            next.is_on_cell = !at.kind(), next.is_in_ride = 0, next.side = side;
            if (!next.found(at, grid, nullptr, ~0u, 0u) || (next.is_on_cell && is_on_path)) continue;
            const float cost = kept(by_length * Search::by_turn(at, side) + each);
            self->reached(next.is_on_cell ? self->on_cell(grid, next.cell, side) : Search::on_path(next.what, side), i, next, side, cost);
        }
    }
    return nullptr;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7dad70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3d, 0x87, 0xe5, 0x00, 0x64};
REWRITE("RepeatsV::BatherNextDone", 0x7dad70, first_0x7dad70, (&next_done), &g_repeats_v);
static const uint8_t first_0x7e7440[] = {0x6a, 0xff, 0x68, 0x4e, 0x96, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsV::WayFound", 0x7e7440, first_0x7e7440, (&way_found), &g_repeats_v);
static const uint8_t first_0x7e8100[] = {0x6a, 0xff, 0x68, 0x7e, 0x96, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsV::NearestFound", 0x7e8100, first_0x7e8100, (&nearest_found), &g_repeats_v);
