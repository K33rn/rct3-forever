// The park's money laid out, month by month; a member of staff who uses a thing step by step; a guest who queues for a ride, rides and gets off;
// an animal that wanders on (tested by tools/equiv/tests/repeats_zzzzzzzq.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzq;

// ---- 0x6bacc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { PUT_ON = 0x6b1640, KEPT_WHOLE = 6, MEASURES = 0x20, AS_WIDE = 0x6a9e50, TICKS = 0x6abd60, LABELLED = 0x67b4f0 };
struct Laid {   // what is put on one window
    uint8_t *self;
    void *part(uint32_t at) const { return in<void *>(self, at); }
    void put_in(void *window, Exact left, Exact top, Exact right, Exact bottom) const {
        const Rect to = {kept(left), kept(top), kept(right), kept(bottom)};
        tell(PUT_ON, window, (uint32_t)KEPT_WHOLE, self, &to);
    }
    void at_place(uint32_t at, float left, float top, float right_by, float bottom_by) const {   // as large as what it shows
        float room[4];
        const float *const size = ask<const float *>(part(at), MEASURES, room);
        put_in(part(at), left, top, (Exact)size[0] + right_by, (Exact)size[1] + bottom_by);
    }
    void at_place(uint32_t at, float left, float top) const { at_place(at, left, top, left, top); }
    void beside(uint32_t at, uint32_t which, Exact is_wide, float gap = 6) const {   // as high as the other, to its right
        void *const other = part(which);
        const float tall = kept(high(other)), top = in<float>(other, Y0);
        const Exact left = (Exact)in<float>(other, X1) + gap;
        put_in(part(at), left, top, left + is_wide, (Exact)tall + top);
    }
    void sized_beside(uint32_t at, uint32_t which, float gap = 6) const {   // as large as what it shows
        const float edge = in<float>(part(which), X1), top = in<float>(part(which), Y0);
        float room[4];
        const float *const size = ask<const float *>(part(at), MEASURES, room);
        const Exact left = (Exact)edge + gap;
        put_in(part(at), left, top, size[0] + left, (Exact)size[1] + top);
    }
    void ticks(uint32_t at, uint32_t kept_in, uint32_t bit, uint32_t text) const {   // a tick box for one of the park's own flags
        tell(TICKS, part(at), the_park() + kept_in, bit);
        const Text label(wide_or_none(::at<const uint16_t *>(text)));
        tell(LABELLED, part(at), &label);
    }
};
void __fastcall finances_laid_out(uint8_t *self) {   // months across, kinds of money down: and what the player may set beside them
    g_repeats_zzzzzzzq++;
    enum : uint32_t { LINE = 0x1302bd8, MODES = 0x1103c58, MODE_NOW = 0x50, MODE_OF = 0xcc, ITS_WIDTH = 4, FEE_TEXT = 0xf61e0c, GAME = 0x440fd0, MONTH_OF = 0x70, MONTH_SHOWN = 0x6ba290 };
    enum Parts : uint32_t {
        CASH = 0xf0, CASH_IS = 0xf4, WORTH = 0xf8, WORTH_IS = 0xfc, FEE = 0x100, FEE_FIXED = 0x104, FEE_SET = 0x108, LOAN = 0x10c, LOAN_IS = 0x110, LOAN_SET = 0x114, LOAN_RATE = 0x118, VALUE = 0x11c, VALUE_IS = 0x120, VALUE_TOO = 0x124,
        FIRST_TICK = 0x128, SECOND_TICK = 0x12c, THIRD_TICK = 0x130, OTHER_HEAD = 0x134, OTHER_IS = 0x138, HEAD = 0x13c, HEAD_IS = 0x140, FREE = 0x144, IS_FREE = 0x148, CELLS = 0x14c, TOTALS = 0x340, KINDS = 0x354, CHANGES = 0x358
    };
    enum : uint32_t { ROWS = 5, KINDS_MANY = 25, IS_SHOWN = 0xd4, HELP = 0x9c, LOOKS = 0x94, ALIGNED = 0x18, MAY_BE_FREE = 0x84, TICKED = 0x68, CELL_KIND = 0x154, CELL_MONTH = 0x158, TOTAL_MONTH = 0x114 };
    const float EACH_MONTH = 85;
    const Laid on = {self};
    in(self, CHANGES) = 0;
    void **const cells = &in<void *>(self, CELLS);
    for (uint32_t i = 0; i < ROWS * KINDS_MANY; i++) {
        deleted(cells[i]);
        cells[i] = nullptr;
    }
    void *&kinds = in<void *>(self, KINDS);
    deleted(kinds);
    kinds = made_new(0xdc, 0x6ba6e0, 0u, 0u);
    const float row = kept((Exact)at<float>(LINE) + 2.0f);
    float names = 170;
    if (void *const modes = at<void *>(MODES))
        if (void *const mode = in<void *>(modes, MODE_NOW))
            if (ask<int32_t>(ask<void *>(mode, MODE_OF), ITS_WIDTH) > 640) names = 230;

    // along the top: what is paid to come in, and whether anything is
    on.at_place(HEAD, 1, 5);
    tell(AS_WIDE, on.part(HEAD_IS), 6u, 0u);
    on.beside(HEAD_IS, HEAD, 100);
    on.ticks(FREE, MAY_BE_FREE, 1, 0x12fc444);
    {
        const float edge = in<float>(on.part(HEAD_IS), X1);
        float room[4];
        const float *const size = ask<const float *>(on.part(FREE), MEASURES, room);
        const Exact left = (Exact)edge + 30.0f;
        on.put_in(on.part(FREE), left, 5, size[0] + left, (Exact)size[1] + 5.0f);
    }
    self[IS_FREE] = in(the_park(), MAY_BE_FREE) != 0;
    on.at_place(OTHER_HEAD, 1, 17);
    tell(AS_WIDE, on.part(OTHER_IS), 6u, 0u);
    on.beside(OTHER_IS, OTHER_HEAD, 100);

    // the kinds' names, and the months beside them, each kind's own only where it is shown
    float y = kept(((Exact)row + 5.0f) + ((Exact)row + row));
    on.at_place(KINDS, 0, y);
    y = kept(((Exact)at<float>(LINE) + 2.0f) * 24.0f + y);
    const float half = kept((Exact)row * 0.5f);
    for (uint32_t month = 0; month < ROWS; month++) {
        int32_t shown = 0;
        const auto column = [&] { return (Exact)(int32_t)(month + 1) * EACH_MONTH + names; };
        for (uint32_t kind = 0; kind < KINDS_MANY; kind++) {
            if (!in<const uint32_t *>(kinds, IS_SHOWN)[kind]) continue;
            void *const cell = made_new(0x15c, 0x6a18b0, 0u, 0u, 0x2014u);
            if (cell) tables_set(cell, {{0, 0xf61d00}, {4, 0xf61cec}, {CELL_KIND, kind}, {CELL_MONTH, month}});
            const Exact top = y - (Exact)shown * row;
            cells[month * KINDS_MANY + kind] = cell;
            on.put_in(cell, names, top, column(), top + row);
            shown++;
        }
        void *const total = made_new(0x118, 0x6aae60, 0u, 0u, 0x14u);
        if (total) tables_set(total, {{0, 0xf61bf0}, {4, 0xf61bdc}, {TOTAL_MONTH, month}});
        in<void *>(self, TOTALS + month * 4) = total;
        const Exact top = (Exact)in<float>(kinds, Y1) + half;
        on.put_in(total, names, top, column(), top + row);
    }

    // below them, a row each: the fee, the value, the cash, the loan, the worth
    const float tall = kept((Exact)at<float>(LINE) * 10.0f);
    const auto down = [&](Exact by) { y = kept(by + y); };
    down((Exact)row * 4.0f);
    on.at_place(FEE, 6, y);
    on.beside(FEE_SET, FEE, EACH_MONTH);
    on.beside(FEE_FIXED, FEE, 70);
    {
        uint32_t room[16];
        const void *const said = tell<const void *>(0x4040f0, room, words(FEE_TEXT), (uint32_t)TEXTS, 1u);
        tell(0xbd14e0, in<uint8_t *>(self, FEE_FIXED) + HELP, said);
        of(0xbd1880, room);
    }
    in(on.part(FEE_FIXED), LOOKS) &= ~ALIGNED;
    down(row);
    on.at_place(VALUE, 5, y);
    tell(AS_WIDE, on.part(VALUE_IS), 6u, 0u);
    on.beside(VALUE_IS, VALUE, 100);
    tell(0x6a7910, on.part(VALUE_TOO), 6u, 0u);
    on.beside(VALUE_TOO, VALUE, tall);
    down(row);
    on.at_place(CASH, 5, y);
    on.beside(CASH_IS, CASH, tall);
    on.sized_beside(LOAN, CASH_IS);
    {
        float room[4];
        const float *const size = ask<const float *>(on.part(LOAN_IS), MEASURES, room);
        on.beside(LOAN_IS, LOAN, size[0]);
    }
    on.beside(LOAN_SET, LOAN, 60);
    on.sized_beside(LOAN_RATE, LOAN_IS);
    down(row);
    on.at_place(WORTH, 6, y);
    {
        void *const worth = on.part(WORTH);
        const Exact left = (Exact)in<float>(worth, X1) + 6.0f;
        on.put_in(on.part(WORTH_IS), left, y, left + tall, high(worth) + y);
    }

    // and what is ticked
    const struct { uint32_t at, bit, text; float top; } TICKED_ONES[] = {{FIRST_TICK, 1, 0x13041b8, 210}, {SECOND_TICK, 2, 0x12fb560, 193}, {THIRD_TICK, 4, 0x12fc188, 176}};
    for (const auto &its : TICKED_ONES) {
        on.ticks(its.at, TICKED, its.bit, its.text);
        on.at_place(its.at, 300, its.top);
    }
    tell(MONTH_SHOWN, self, in(called<void *>(GAME), MONTH_OF));
}

// ---- what both guests have --------------------------------------------------------------------------------------------------------------------------------------------------
enum Guest : uint32_t {
    POSE = 0x50, PLACE = 0x80, STRENGTH = 0x94, MOVE = 0xb8, MOVED_FOR = 0xbc, SPEED = 0x118, MOVE_WALKS = 0x11c, DOES = 0x190, STEP = 0x194, GOES_BY = 0x198, WAITS_FOR = 0x1a4, GOES_TO = 0x1bc, GOES_HANDLE = 0x1c0, MOVE_STANDS = 0x318
};
enum : uint32_t { MOVES_LAST = 0xfc35d8, DOES_NEXT = 0x7cd220, WALKS_UP_TO = 0x7c2f40, FOLLOWS_WAY = 0x7c4970, MOVES_ON = 0x13c, OBJECT = 0xc };
float lasts(uint32_t move) { return at<const float[]>(MOVES_LAST)[move]; }
void does_next(uint8_t *self, uint32_t what, uint32_t from = 0) { tell(DOES_NEXT, self, what, from); }
bool walks_up_to(uint8_t *self, const void *to, const void *ahead, float time) { return tell<uint8_t>(WALKS_UP_TO, self, to, ahead, kept((Exact)time * in<float>(self, SPEED))) != 0; }

// ---- 0x73ee90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall uses_it_by_steps(uint8_t *self, float time) {   // looks for one, goes there, sits down to it, turns round, gets up; false when it is over
    g_repeats_zzzzzzzq++;
    enum Steps : int32_t { LOOKS, COMES, BEGINS, CHANGES, TURNS, LEAVES, IS_OVER };
    enum : uint32_t { KIND = 0x13d01dc, VOICES = 0x1306c68, SAYS = 0xe0, NONE_FREE = 0xf3, TRIED = 0x510, TRIED_MANY = 0x518, LOAD = 0x51c, RESULT = 0x520, AREA = 0x52c, BEGUN = 0xdc, TAKES = 0xd, BRINGS = 0xe, IS_LOST = 0x100, MOVE_TURNS = 0x11c, MOVE_WAITS = 0x318 };
    enum Results : uint32_t { WENT = 1, OFF_THE_PARK = 3 };
    const float A_WHILE = 4, HALF_ROUND = 1.57079637f;
    int32_t &step = in<int32_t>(self, STEP);
    if (step >= IS_OVER) return false;
    uint32_t &move = in(self, MOVE), &load = in(self, LOAD);
    float &moved_for = in<float>(self, MOVED_FOR);
    const auto with_load = [&load](uint32_t one, uint32_t other) -> uint32_t { return load == 1 ? one : load == 2 ? other : 0; };
    const auto walks = [&] { return with_load(0x14e, 0x158); };
    const auto lets_go = [self] { reference(self, GOES_TO).let_go(); };
    const auto gives_up = [&] {
        does_next(self, 0);
        in<float>(self, WAITS_FOR) = A_WHILE;
        lets_go();
    };
    void *const handle = in<void *>(self, GOES_HANDLE);
    uint8_t *const thing = in(handle, OBJECT) ? part_of(self + GOES_HANDLE, KIND) : nullptr;
    if (!thing && step > LOOKS && step <= LEAVES) {
        gives_up();
        in(self, RESULT) = WENT;
    }
    Matrix pose;
    switch (step) {
    case LOOKS: {
        if (in(in<void *>(self, GOES_HANDLE), OBJECT)) {   // (there is one: on the way to it)
            move = walks();
            const int32_t how = tell<int32_t>(FOLLOWS_WAY, self, time);
            if (how == 1) gives_up();
            else if (how == 2) {
                step = COMES;
                move = walks();
                moved_for = 0;
            }
            break;
        }
        const Way way;
        const uint32_t where = in(self, DOES) == BRINGS ? tell(0x73e6b0, self, 0u) : 0;   // (near to that, if it has one to go back to)
        if (void *const found = tell<void *>(0x73e180, self, &way, where)) {
            refers_to(self + GOES_TO, found);
            tell(0xb88270, found, &pose);
            tell(0x7e5190, self + GOES_BY, &way);
            move = walks();
            ask(self, BEGUN);
            break;
        }
        // none: that is said, and the last one tried is told
        if (!at(VOICES))
            if (void *const room = memory(0x58)) tell(0x7a70a0, room, 0u, 0u, 0u);
        if (void *const says = of<void *>(0x7a66b0, at<void *>(VOICES)))
            call_in_place(in(*(void **)says, SAYS), says, 4 + 2 * 0x14, [](uint8_t *area, void *guest) {
                of(0x42e030, area + 4 + 0x14);
                tell(0x40f6e0, area + 4, guest);
                *(uint32_t *)area = NONE_FREE;
            }, self);
        if (in(self, DOES) == BRINGS && in<int32_t>(self, TRIED_MANY) > 0) {
            Reference &last = in<Reference *>(self, TRIED)[in<int32_t>(self, TRIED_MANY) - 1];
            if (void *const its = last.its<KIND>()) tell(0xb885c0, its, self);
            in(self, TRIED_MANY)--;
        }
        const uint32_t stands = with_load(0x14d, 0x157);
        if (move != stands) move = stands, moved_for = 0;
        gives_up();
        break;
    }
    case COMES: {
        tell(0xb88270, thing, &pose);
        const Bits to = pose.bits();
        const struct { float x; uint32_t y; float z; } ahead = {-pose[8], pose.all[9], -pose[10]};   // (facing it)
        if (walks_up_to(self, &to, &ahead, time)) break;
        step = BEGINS;
        move = with_load(0x151, 0x15a);
        moved_for = 0;
        of(0xb88390, thing);
        break;
    }
    case BEGINS:
        if (!(moved_for > lasts(move))) break;
        step = CHANGES;
        [[fallthrough]];
    case CHANGES: {   // what was held is left there, or something is taken
        const auto now_holds = [&](uint32_t what, uint32_t how_strong) {
            if (load == what) return;
            load = what;
            in(self, MOVE_TURNS) = walks();
            in(self, MOVE_WAITS) = with_load(0x14d, 0x157);
            in(self, STRENGTH) = how_strong;
        };
        if (in(self, DOES) == TAKES) now_holds(1, 2);
        else if (in(self, DOES) == BRINGS) now_holds(2, 1);
        step = TURNS;
        move = with_load(0x152, 0x15b);
        moved_for = 0;
        [[fallthrough]];
    }
    case TURNS:
        if (moved_for == 0) {
            tell(0xb88300, thing, &pose);
            Turn turn = turn_in(pose);
            tell(0xbeddc0, &turn, HALF_ROUND);
            turn.counted();
            in<Matrix>(self, POSE) = placed_at(turn, &pose.all[12]);
            of(0xb88390, thing);
            break;
        }
        if (!(moved_for > lasts(move))) break;
        of(0x7c2950, self);
        move = walks();
        moved_for = 0.7f;
        step = LEAVES;
        in(self, RESULT) = WENT;
        break;
    case LEAVES: {   // two steps to the side, and then wherever that is
        tell(0xb88300, thing, &pose);
        const Bits side = *(const Bits *)pose.all;
        const Place &its = pose.place();
        const Place to = {kept((Exact)its.x + (Exact)pose[0] * 2), kept((Exact)its.y + (Exact)pose[1] * 2), kept((Exact)its.z + (Exact)pose[2] * 2)};
        if (walks_up_to(self, &to, &side, time)) break;
        lets_go();
        const uint32_t x = in(self, PLACE), z = in(self, PLACE + 8);
        Cell cell;
        tell(0x8bcc90, grid_there(), x, z, &cell.x, &cell.z);
        uint8_t *const park = called<uint8_t *>(0x491140);
        enum : uint32_t { AREAS_ACROSS = 0x64, AREAS_ALONG = 0x68, AREAS = 0x6c, EACH = 6 };
        const int32_t across = in<int32_t>(park, AREAS_ACROSS);
        const int32_t area = cell.x >= across || cell.z >= in<int32_t>(park, AREAS_ALONG) ? -1 : in<const int32_t *>(park, AREAS)[(across * cell.z + cell.x) * EACH];
        in<int32_t>(self, AREA) = area;
        if (area == -1) {
            in(self, RESULT) = OFF_THE_PARK;
            does_next(self, IS_LOST);
        } else step = IS_OVER;
        break;
    }
    }
    return true;
}

// ---- 0x7dd270 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Rider : uint32_t { NAME_ONE = 0x20, OWN_MOTION = 0x270, IS_IN_MOTION = 0x274, RIDES_AS = 0x2b4, ENTRANCE = 0x2b8, ITS_SEAT = 0x2bc, BESIDE = 0x2d8, QUEUED_FOR = 0x2dc, STOOD_FOR = 0x2e0, FRIENDS = 0x30c };
enum : uint32_t { PATHS = 0x40a010, SQUARE_AT = 0x71b370, NEXT_SQUARE = 0x52f2f0, IN_SQUARE = 0x726a10, SHIFTED = 0x727050, HEIGHT_OF = 0x7c22e0, TURNS_TO = 0x7c6280, WALKS_TO = 0x7c2970, STANDS_BY = 0x7ce8b0, WALKS_ON = 0x7c3100, LEAVES_LINE = 0x7ce720, KEEPS_HEIGHT = 0x7c2f90 };
struct Friend { Friend *next, *before; void *its; };
struct Friends { Friend *first, *last; };
struct Queuer {
    uint8_t *self, *ride;
    float time;
    enum Steps : uint32_t { JOINS, GOES_UP, WAITS, IS_CALLED, GETS_IN, RIDES, GETS_OUT, GOES_OFF };
    enum : uint32_t { A_RIDE = 7, WALKS = 10, IN_FRONT = 0xd0, BEHIND = 0xd1, NEXT_TO = 0x64, ITS_HEIGHT = 0x20 };

    uint32_t &step() const { return in(self, STEP); }
    bool is_at(uint32_t which) const { return in(self, DOES) == A_RIDE && step() == which; }
    void gives_up() const { does_next(self, 0); }
    void *entrance() const { return in<void *>(self, ENTRANCE); }
    void stands_as_before() const { in(self, MOVE) = in(self, MOVE_STANDS); }
    void gets_off() const {
        of(LEAVES_LINE, self);
        of(0x7622d0, self + ITS_SEAT);
        step() = GOES_OFF;
    }
    static void *square_at(const void *place, void *height) { return tell<void *>(SQUARE_AT, called<void *>(PATHS), place, height); }
    void stands() const {   // its standing begun, or gone on with from its start
        float &moved_for = in<float>(self, MOVED_FOR);
        const uint32_t move = in(self, MOVE);
        if (move != in(self, MOVE_STANDS)) {
            ask(self, MOVES_ON);
            moved_for = 0;
        } else if (const float whole_move = lasts(move); moved_for >= whole_move) {
            const float times = kept((Exact)moved_for / whole_move + 0.0001f), all = kept(below(times));
            moved_for = kept(moved_for - (Exact)all * whole_move);
            ask(self, MOVES_ON);
        }
        stands_as_before();
    }
    bool is_last_friend() const {
        const Friend *const last = in<const Friends *>(self, FRIENDS)->last;
        return !last->before || !last;
    }
    void stands_by() const { tell(STANDS_BY, self, time, ride); }
    void stands_in_line() const {
        if (!is_last_friend()) return;
        if (step() == GOES_UP) step() = WAITS;
        stands_by();
    }
    static float beside_of(const Friend *one) { return in<float>(reference(one->its, 0).its<PERSON>(), BESIDE); }

    void joins() const;
    void waits() const;
    void waits_in_line(uint8_t *queue, uint8_t *first, uint8_t *last, void *square) const;
    void waits_without_line(void *square) const;
    void gets_in() const;
    void gets_out() const;
};
void Queuer::joins() const {   // with a place across the queue that friends before and after leave free
    of(LEAVES_LINE, self);
    uint8_t is_there = 0;
    if (!tell<uint8_t>(0x535cc0, ride, self, entrance(), &is_there)) return gives_up();
    step() = is_there ? GOES_UP : WAITS;
    in(self, QUEUED_FOR) = 0, in(self, STOOD_FOR) = 0;
    in<int32_t>(self, RIDES_AS) = -1;
    float one = -1;
    const auto friends = [this] { return in<const Friends *>(self, FRIENDS); };
    if (const Friend *const last = friends()->last; last->before && last) one = beside_of(last);
    float other = one;
    if (const Friend *const first = friends()->first; first->next && first) other = beside_of(first);
    if (other > one) {
        const float was = one;
        one = other, other = was;
    }
    if ((Exact)one - other > 1.0f) {   // (nearer the other way round)
        const float was = one;
        one = other, other = kept((Exact)was - 2.0f);
    }
    const Exact beside = (luck() * (1.2f - ((Exact)one - other)) + one) + 0.4f;
    in<float>(self, BESIDE) = kept(beside);
    if (beside > 1.0f) in<float>(self, BESIDE) = kept(beside - 2.0f);
}
void Queuer::waits() const {
    if (!in(self, FRIENDS)) return gives_up();
    for (const uint32_t at : (const uint32_t[]){QUEUED_FOR, STOOD_FOR}) in<float>(self, at) = kept((Exact)time + in<float>(self, at));
    const Bits here = in<Bits>(self, PLACE);
    void *const square = square_at(&here, nullptr);
    enum : uint32_t { LINE_OF = 0x532930, FIRST = 0x44, LAST = 0x54 };
    if (uint8_t *const queue = tell<uint8_t *>(LINE_OF, ride, entrance())) {
        const Friend *const first = in<const Friend *>(queue, FIRST), *const last = in<const Friend *>(queue, LAST);
        if (first->next && first && first->its && last->its) return waits_in_line(queue, (uint8_t *)first->its, (uint8_t *)last->its, square);
    }
    waits_without_line(square);
}
void Queuer::waits_in_line(uint8_t *queue, uint8_t *first, uint8_t *last, void *square) const {
    uint8_t *its_path = nullptr, *ahead = nullptr;   // (the part of the queue it is on, and the one after)
    if (square) {
        its_path = of<uint8_t *>(0x71a900, square);
        if (!its_path) {   // on the path before the queue
            const uint8_t side = last[IN_FRONT];
            if (square != (side <= 4 ? in<void *>(last, NEXT_TO + side * 4) : nullptr)) return gives_up();
            ahead = last;
        } else {
            if (of<uint8_t *>(0x7291a0, its_path) != queue) return gives_up();
            const uint8_t side = its_path[BEHIND];
            if (its_path == first) ahead = its_path;
            else if (side < 4)
                if (void *const next = in<void *>(its_path, NEXT_TO + side * 4)) ahead = of<uint8_t *>(NEXT_SQUARE, next);
        }
    }
    // up to whoever is in front, or to where the queue starts
    union { Bits bits; Place place; } to;
    uint8_t *on = nullptr;
    bool is_behind = false;
    const auto middle_of = [&to](uint8_t *part, uint32_t side, float how_far) {
        Bits room;
        to.bits = *tell<const Bits *>(IN_SQUARE, part, &room, side, how_far);
    };
    if (uint8_t *const other = of<uint8_t *>(0x7ca7b0, self)) {
        to.bits = in<Bits>(other, PLACE);
        if (void *const its = square_at(&to, nullptr)) {
            on = of<uint8_t *>(NEXT_SQUARE, its);
            is_behind = true;
            if (!on) on = ahead;
        }
    } else {
        on = first;
        middle_of(first, first[BEHIND], 0.2f);
        in<float>(self, BESIDE) = 0.8f;
    }
    if (!ahead || !on) return gives_up();
    if (on != its_path && on != ahead) {   // (not past the next part)
        on = ahead;
        middle_of(ahead, ahead[IN_FRONT], 1);
        is_behind = false;
    }
    tell(SHIFTED, on, &to, in<float>(self, BESIDE), (uint32_t)on[IN_FRONT], (uint32_t)on[BEHIND]);
    const auto on_ground = [](Place &place) {
        uint8_t *const grid = grid_known();
        void *const paths = called<void *>(PATHS);
        place.y = kept(((Exact(__fastcall *)(const void *, void *, void *))HEIGHT_OF)(&place, paths, grid));
    };
    on_ground(to.place);
    tell(TURNS_TO, self, &to, 7.0f, 0u);
    const auto far_off = [&] {
        const Place &here = in<Place>(self, PLACE);
        const float x = kept((Exact)to.place.x - here.x);
        const Exact y = (Exact)to.place.y - here.y, z = (Exact)to.place.z - here.z;
        return root(((Exact)x * x + z * z) + y * y);
    };
    if (in(self, MOVE) != in(self, MOVE_WALKS) && far_off() < (is_behind ? 0.5f : 0.2f)) {   // near enough to stay
        stands();
        return stands_in_line();
    }
    const uint32_t step_was = step();
    if (step_was == GOES_UP) in(self, MOVE_WALKS) = WALKS;
    if (is_behind && far_off() < 0.7f) {
        if (in(self, MOVE_WALKS) == WALKS) in(self, MOVE_WALKS) = 0;
        if (step_was == GOES_UP) step() = WAITS;
    }
    of(WALKS_ON, self);
    if (!tell<uint8_t>(WALKS_TO, self, &to, kept((Exact)time * in<float>(self, SPEED)), is_behind ? 0.3f : 0.05f)) {
        stands();
        stands_in_line();
    }
    const Bits here = in<Bits>(self, PLACE);
    float over = 0;
    void *const under = square_at(&here, &over);
    if (under && (under == square || under == ahead)) in<float>(self, PLACE + 4) = kept(ask<Exact>(under, ITS_HEIGHT) + over);
    else of(KEEPS_HEIGHT, self);
}
void Queuer::waits_without_line(void *square) const {
    enum : uint32_t { STANDS_BEFORE = 0x68, PLACE_BEFORE = 0x536400, IS_SECOND = 0x6b5920 };
    step() = WAITS;
    if (!square || square != ask<void *>(ride, STANDS_BEFORE, entrance())) return gives_up();
    Place to;
    const bool is_second = of<uint32_t>(IS_SECOND, self) != 0;
    if (!tell<uint8_t>(PLACE_BEFORE, ride, entrance(), &to, (uint32_t)is_second)) return gives_up();
    if (!is_last_friend() && !reference(self, ITS_SEAT).its<SEAT>()) return stands();
    uint8_t *const grid = grid_known();
    void *const paths = called<void *>(PATHS);
    to.y = kept(((Exact(__fastcall *)(const void *, void *, void *))HEIGHT_OF)(&to, paths, grid));
    const Place &here = in<Place>(self, PLACE);
    const float x = kept((Exact)to.x - here.x);
    const Exact y = (Exact)to.y - here.y, z = (Exact)to.z - here.z;
    if ((z * z + y * y) + (Exact)x * x > 0.1f) {
        of(WALKS_ON, self);
        tell(TURNS_TO, self, &to, 7.0f, 0u);
        tell(WALKS_TO, self, &to, kept((Exact)time * in<float>(self, SPEED)), 0u);
        of(KEEPS_HEIGHT, self);
    } else {
        stands();
        stands_by();
    }
}
void Queuer::gets_in() const {
    of(WALKS_ON, self);
    Matrix seat;
    if (!tell<uint8_t>(0x5351e0, ride, entrance(), &seat)) return gives_up();
    tell(0x5355b0, ride, entrance());
    if (walks_up_to(self, &seat.all[12], &seat.all[8], time)) return;
    ask(self, MOVES_ON);
    stands_as_before();
    in(self, MOVED_FOR) = 0;
    step() = RIDES;
    tell(0x535450, ride, self, entrance(), in(self, QUEUED_FOR));
}
void Queuer::gets_out() const {   // to a place beside the attraction's piece there
    enum : uint32_t { WAY_OUT = 0x5316a0, ITS_PIECE = 0x94, PIECE_POSE = 0xf0 };
    of(WALKS_ON, self);
    if (tell<void *>(WAY_OUT, ride, entrance())) {
        void *const out = tell<void *>(WAY_OUT, ride, entrance());
        const Matrix &pose = in<Matrix>(reference(out, ITS_PIECE).its<ATTRACTION>(), PIECE_POSE);
        const Exact no_x = (Exact)pose[4] * 0.0f, no_z = (Exact)pose[6] * 0.0f;
        const float no_y = kept((Exact)pose[5] * 0.0f);
        const auto facing = [&pose](uint32_t i) { return ((Exact)pose[12 + i] + pose[8 + i]) * 0.0f - (Exact)pose[i] * 1.0f; };
        const Place ahead = {kept(facing(0) + no_x), kept(facing(1) + no_y), kept(facing(2) + no_z)};
        const auto before = [&pose](uint32_t i) { return ((Exact)pose[i] * -2.2f - (Exact)pose[8 + i] * 0.8f) + pose[12 + i]; };
        const Place to = {kept(before(0) + no_x), kept(before(1) + no_y), kept(before(2) + no_z)};
        if (walks_up_to(self, &to, &ahead, time)) return;
    }
    gives_up();
}
void __thiscall queues_and_rides(uint8_t *self, float time) {
    g_repeats_zzzzzzzq++;
    enum : uint32_t { RIDE_KIND = 0x12f51b4, RIDE_STATE = 0x70, IS_SHUT = 2, GATE = 0x140, GATE_IS_OPEN = 0x3c, GATE_OPENS = 0x5c, CAR_OF = 0xe0, CAR_HOLDS = 0x540, CAR_DOES = 0x190, CAR_GOES = 0xe, BEFORE_IT_ENDS = 0x130, LEFT = 0x40, FALLS = 8 };
    void *const handle = in<void *>(self, GOES_HANDLE);
    uint8_t *const ride = in(handle, OBJECT) ? part_of(self + GOES_HANDLE, RIDE_KIND) : nullptr;
    const Queuer it = {self, ride, time};
    if (!ride) it.gives_up();
    else if (in(ride, RIDE_STATE) != IS_SHUT || ask<uint8_t>(ride + GATE, GATE_IS_OPEN) || ask<uint8_t>(ride + GATE, GATE_OPENS)) {
        if (in<int32_t>(self, STEP) < Queuer::GETS_IN) it.gives_up();
        else it.gets_off();
    }
    if (it.is_at(Queuer::JOINS)) it.joins();
    if (it.is_at(Queuer::GOES_UP) || it.is_at(Queuer::WAITS)) it.waits();
    if (it.is_at(Queuer::IS_CALLED)) it.step() = Queuer::WAITS;
    if (it.is_at(Queuer::GETS_IN)) it.gets_in();
    if (it.is_at(Queuer::RIDES)) {
        it.stands_as_before();
        tell(0x5355b0, ride, it.entrance());
        const uint8_t *const car = ask<const uint8_t *>(ride, CAR_OF, it.entrance());
        const auto is_its = [&] {
            const uint32_t *const held = in<const uint32_t *>((void *)car, CAR_HOLDS);
            return held[0] == in(self, NAME_ONE) && held[1] == in(self, NAME_ONE + 4) && in((void *)car, CAR_DOES) == CAR_GOES;
        };
        if (!car || !is_its()) it.gets_off();
    }
    if (it.is_at(Queuer::GETS_OUT)) {
        tell(0x5355b0, ride, it.entrance());
        if (in<float>(self, MOVED_FOR) > lasts(in(self, MOVE))) {
            if (!reference(self, ITS_SEAT).its<SEAT>()) it.gives_up();
            else {
                does_next(self, FALLS, ~0u);
                ask(self, BEFORE_IT_ENDS, ride);
                ask(reference(self, ITS_SEAT).its<SEAT>(), LEFT);
            }
        }
    }
    if (it.is_at(Queuer::GOES_OFF)) it.gets_out();
    if (in(self, DOES)) return;
    of(LEAVES_LINE, self);   // it does nothing now
    in(self, WAITS_FOR) = 0;
    ask(self, MOVES_ON);
    it.stands_as_before();
    in(self, MOVED_FOR) = 0;
    if (in(self, IS_IN_MOTION)) tell(0x7dc790, self + OWN_MOTION, 0u);
}

// ---- 0xb65d60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall wanders_on(uint8_t *self, float time, uint8_t *thing) {   // turned a little each time, one way for a while and then maybe the other
    g_repeats_zzzzzzzq++;
    enum Wanderer : uint32_t {
        HOW_FAST = 0x74, PUSHED_X = 0x7c, PUSHED_Z = 0x80, PUSHED_BACK_X = 0x84, PUSHED_BACK_Z = 0x88, HEADS = 0x90, DIRECTION = 0xa0, TURNS_LEFT = 0xb0, TURNED = 0xb4, IS_CROWDED = 0xbd, HAS_ROOM = 0xc0, GOES_STRAIGHT = 0xc8, IS_LED = 0xfd, SINCE_PUSHED = 0x100
    };
    enum : uint32_t { ITS_POSE = 0x50, ITS_SHAPE = 0xe4, HOW_LARGE = 0x10, UP = 0x10f2ea0, TURNED_ABOUT = 0xbfb0b0, MANY_NEAR = 4 };
    const float A_LITTLE = 0.005f;
    const Matrix pose = in<Matrix>(thing, ITS_POSE);
    const Place &is = pose.place();
    const Bits was = pose.bits();
    grid_known();
    Bits turn[3][2];   // (three rows of four, the last of each not used)
    uint32_t *const rows = (uint32_t *)turn;
    for (uint32_t r = 0; r < 3; r++) memcpy(rows + r * 4, &pose.all[r * 4], sizeof(Bits));
    const uint32_t large = in(in<void *>(thing, ITS_SHAPE), HOW_LARGE);
    for (const uint32_t at : (const uint32_t[]){PUSHED_X, PUSHED_Z, PUSHED_BACK_X, PUSHED_BACK_Z}) in(self, at) = 0;
    const int32_t others = tell<int32_t>(0xb63260, self, thing, 0u);
    self[HAS_ROOM] = self[IS_LED] || others < MANY_NEAR;
    tell(TURNED_ABOUT, self + DIRECTION, (uint32_t)UP, self[TURNS_LEFT] ? A_LITTLE : -A_LITTLE);
    const Exact turned = (Exact)in<float>(self, TURNED) + A_LITTLE;
    in<float>(self, TURNED) = kept(turned);
    if (!(turned < 2.3561945f)) {
        self[TURNS_LEFT] = any() % 2 != 0;
        in(self, TURNED) = 0;
    }
    union { Bits bits; Place place; } to;
    const Place &heads = in<Place>(self, HEADS);
    float &since = in<float>(self, SINCE_PUSHED);
    if (self[GOES_STRAIGHT]) to.bits = in<Bits>(self, HEADS);
    else {
        const Place &direction = in<Place>(self, DIRECTION);
        const Place more = {kept((Exact)direction.x * 0.0f), kept((Exact)direction.y * 0.0f), kept((Exact)direction.z * 0.0f)};
        const bool is_due = since > 1.0f;
        if (is_due) since = 0;
        if (is_due && others) {   // away from those who are near, once a second
            const Exact x = ((Exact)in<float>(self, PUSHED_Z) - in<float>(self, PUSHED_BACK_Z)) + 0.0f, z = ((Exact)in<float>(self, PUSHED_X) - in<float>(self, PUSHED_BACK_X)) + 0.0f;
            to.place = {kept((Exact)kept(x + heads.x) + more.x), kept((Exact)kept((Exact)0.0f + heads.y) + more.y), kept((z + heads.z) + more.z)};
        } else {
            to.place = {kept((Exact)heads.x + more.x), kept((Exact)heads.y + more.y), kept((Exact)heads.z + more.z)};
            if (!is_due) since = kept((Exact)time + since);
        }
    }
    if (!self[IS_CROWDED]) in<Bits>(self, HEADS) = to.bits;
    else to.bits = in<Bits>(self, HEADS);
    if (!self[IS_LED]) tell(0xb61800, self, &to, large, rows, time);
    Place &way = to.place;
    const Exact far_off = root(((Exact)way.z * way.z + (Exact)way.y * way.y) + (Exact)way.x * way.x);
    Exact ahead = 1;
    if (far_off != 0) {
        const Exact by = 1.0f / far_off;
        way.x = kept(by * way.x), way.y = kept(by * way.y), ahead = by * way.z;
    }
    const float fast = in<float>(self, HOW_FAST);
    const float fast_x = kept((Exact)way.x * fast), fast_y = kept((Exact)way.y * fast);
    const Exact x = (Exact)fast_x * time;
    const float y = kept((Exact)fast_y * time), z = kept((Exact)fast * ahead * time);
    way = {kept(x), y, z};
    const Place next = {kept((Exact)is.x + x), kept((Exact)y + is.y), kept((Exact)z + is.z)};
    tell(0xb651d0, self, &was, &next, rows, &way, self + DIRECTION, thing, time, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6bacc0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x35, 0xf7, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZQ::FinancesLaidOut", 0x6bacc0, first_0x6bacc0, (&finances_laid_out), &g_repeats_zzzzzzzq);
static const uint8_t first_0x73ee90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x6f, 0xdc, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZQ::UsesItBySteps", 0x73ee90, first_0x73ee90, (&uses_it_by_steps), &g_repeats_zzzzzzzq);
static const uint8_t first_0x7dd270[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZQ::QueuesAndRides", 0x7dd270, first_0x7dd270, (&queues_and_rides), &g_repeats_zzzzzzzq);
static const uint8_t first_0xb65d60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZQ::WandersOn", 0xb65d60, first_0xb65d60, (&wanders_on), &g_repeats_zzzzzzzq);
