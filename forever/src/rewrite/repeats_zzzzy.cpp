// More of the same kind: things kept in files read back, pools made in land and looked at, lines between squares, a guest's places to go, lights,
// windows ended, names that no other has, models split into parts that the card can take.
#include "land_heights.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzy;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <uint32_t N> void deleted_all(void *self, const uint16_t (&where)[N]) {
    for (const uint16_t one : where) deleted(in<void *>(self, one));
}
void freed_at(void *self, uint32_t where) {
    if (!in(self, where)) return;
    freed(in<void *>(self, where));
    in(self, where) = 0;
}
void all_deleted(void *self, uint32_t where) {   // a list of them: where they are, then how many
    for (int32_t i = 0; i < in<int32_t>(self, where + 4); i++) deleted(in<void **>(self, where)[i]);
}
void *many_made(uint32_t size, uint32_t many, uint32_t maker, uint32_t ender) {   // (how many there are stands before them)
    uint32_t *const all = (uint32_t *)room_for_many(size * many + 4);
    if (!all) return nullptr;
    all[0] = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(all + 1, size, many, maker, ender);
    return all + 1;
}
struct Listed { Listed *next, *prev; void *its; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
int32_t at_least(int32_t a, int32_t b) { return a > b ? a : b; }
int32_t at_most(int32_t a, int32_t b) { return a < b ? a : b; }

// ---- 0x809020 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Written {   // a file written to, and a sum by which it is known to be whole
    uint32_t unknown0[4], sum;
    uint16_t key;
    void write(const void *from, int32_t bytes) {
        tell(0xbe4060, this, from, bytes);
        for (int32_t i = 0; i < bytes; i++) {
            const uint8_t one = (uint8_t)(key >> 8) ^ ((const uint8_t *)from)[i];
            key = (uint16_t)(0x58bf - (uint16_t)(one + key) * 0x3193);
            sum += one;
        }
    }
};
static_assert(offsetof(Written, key) == 0x14);
void __thiscall text_written(uint8_t *self, uint8_t *thing, Written *to) {   // its size, a mark, then its letters
    g_repeats_zzzzy++;
    enum : uint32_t { WHERE = 0x28, MARK = 0xefefefef };
    const Block &text = in<Block>(thing, in(self, WHERE));
    const int32_t many = text->length;
    const uint32_t bytes = many * 2 + 4, mark = MARK;
    to->write(&bytes, sizeof bytes);
    to->write(&mark, sizeof mark);
    Text own(text);
    own.block->holders++;
    const uint16_t *const letters = &own_letter(own.block, 0);
    if (many > 0) to->write(letters, many * 2);
}

// ---- 0x7a13c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall goes_there(uint8_t *self, void *there, uint32_t how, uint8_t is_now, void *whose) {   // where a guest will go: at once, or once it has been where it already goes
    g_repeats_zzzzy++;
    enum : uint32_t { STATE = 0x190, READY_FOR = 0x408, FIRST = 0x540, LAST = 0x550, PATHS = 0x130625c, FINDER = 0x1309e20, HOW = 0x28, STEP = 0x30, LEAVES = 1, WALKING = 2 };
    struct alignas(16) Place { uint32_t x, y, z; float w; };
    struct Ends { void *from, *to; uint8_t a, b, c, unused; uint16_t d; };
    struct Goal { uint32_t unknown0[5], other[5]; uint32_t how, unknown2c, step; };
    static_assert(offsetof(Goal, how) == HOW && offsetof(Goal, step) == STEP);
    bool is_later = !is_now, is_ready = false, is_begun = false;
    Listed *&first = in<Listed *>(self, FIRST);
    if (Listed *const now = or_none(first))
        if (((Goal *)now->its)->how & LEAVES && how != LEAVES) is_later = false;
    switch (in(self, STATE)) {
    case 0: case 4: case 0xe: case 0xf: case 0x13: case 0x14:
        is_ready = true;
        if (!(in(self, READY_FOR) & how)) is_later = true;
        break;
    default: is_later = true;
    }
    Place to, from;
    to.w = 0x1.fffffep127f;
    const bool is_known = ask<uint8_t>(there, 0x30, &to, 1u) != 0;
    one_of(PATHS, 0xd0, 0x7232c0);
    void *const square = tell<void *>(0x71b370, at<void *>(PATHS), tell<void *>(0x7a06d0, self, &from), 0u);
    void *const its_square = tell<void *>(0x71b370, one_of(PATHS, 0xd0, 0x7232c0), &to, 0u);
    struct Way {
        uint32_t words[3];
        Way() { of(0x7e50e0, this); }
        Way(const Way &) = delete;
        ~Way() { of(0x7e5100, this); }
    };
    const Ends ends = {square, its_square, 0, 0, 0xff, 0, 0xffff};
    Way way;
    if (!is_known || !square || !its_square) return 0;
    if (!at(FINDER)) {
        void *const room = memory(0x10);
        at(FINDER) = room ? of(0x7e6ea0, room) : 0;
    }
    if (!tell<uint8_t>(0x7e8ca0, at<void *>(FINDER), &ends, &way, 1u, 1.0f, 0.5f)) return 0;
    Goal *goal = (Goal *)memory(sizeof(Goal));
    if (goal) goal = tell<Goal *>(0x79f970, goal, there, how, ask(there, 0x28), whose);
    const auto listed = [&goal] {
        Listed *const one = (Listed *)memory(sizeof(Listed));
        if (one) one->its = goal;
        return one;
    };
    const auto put_before = [](Listed *next, Listed *one) {
        one->next = next;
        one->prev = next->prev;
        next->prev->next = one;
        next->prev = one;
    };
    if (is_later) {
        if (!or_none(first) && is_ready) is_begun = true;
        Listed *const last = in<Listed *>(self, LAST);
        Listed *before = nullptr;   // (it leaves when it has been everywhere else, but nothing comes before the one it goes to now)
        if (goal->how != LEAVES)
            for (Listed *one = last->prev ? last : nullptr; one;) {
                if (((Goal *)one->its)->how != LEAVES) break;
                before = one;
                one = one->prev->prev ? one->prev : nullptr;
            }
        if (before && before != or_none(first)) put_before(before, listed());
        else put_before(in<Listed *>(self, LAST)->next, listed());
    } else {
        if (Listed *const now = or_none(first)) {
            Goal *const its = (Goal *)now->its;
            if (its->step == WALKING) {
                of(0x79e460, now);
                if (void *const gone = now->its) {
                    reference_gone(gone, 0x14);
                    reference_gone(gone, 0);
                    destroyed(gone);
                }
                destroyed(now);
            } else its->step = 0;
        }
        Listed *const one = listed();
        put_before(first, one);
        is_begun = true;
    }
    tell(0x4debc0, whose, self);
    if (is_begun) {
        goal->step = 1;
        tell(0x7a0930, self, goal);
    }
    return 1;
}

// ---- 0x943360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Half { uint32_t unknown0; void *pool; uint32_t unknown8, mark, is_shut, unknown14; };   // of a square of land, cut from corner to corner
static_assert(sizeof(Half) == 0x18);
struct Halves {
    uint32_t unknown0[0x16];
    uint8_t wide, unknown59[3];
    Half (*all)[2];
    uint32_t mark;
    bool is_marked(const Half &half) const { return half.mark == mark && !half.is_shut; }
    template <class F> void each(const uint8_t *land, F found) {   // of those under the land
        for (uint8_t row = 0; row < land[5]; row++)
            for (uint8_t column = 0; column < land[4]; column++)
                for (uint8_t k = 0; k < 2; k++)
                    if (Half &half = all[wide * row + column][k]; is_marked(half)) found(half, column, row, k);
    }
};
static_assert(offsetof(Halves, all) == 0x5c);
uint8_t *__thiscall pool_made(Halves *self, uint32_t how, int32_t number) {   // where the land was marked; by the first number that is free when it is given none
    g_repeats_zzzzy++;
    enum : uint32_t { KEPT = 0x160, KEPT_MANY = 0x164, NUMBER = 0x3c };
    struct Kept { uint32_t is_used, more[2]; };
    uint8_t *const land = (uint8_t *)&land_made();
    void *const room = memory(0x9c);
    uint8_t *const pool = room ? tell<uint8_t *>(0x910100, room, how) : nullptr;
    if (number < 0) {
        const int32_t many = in<int32_t>(self, KEPT_MANY);
        const Kept *const all = in<const Kept *>(self, KEPT);
        for (number = 0; number < many && all[number].is_used;) number++;
        if (number >= many) number = many;
    }
    in(pool, NUMBER) = number;
    tell(0x942320, self, number);
    self->each(land, [&](Half &half, uint8_t, uint8_t, uint8_t) {
        tell(0x93cd30, &half, pool);
        tell(0x93cc50, &half, land);
    });
    return pool;
}

// ---- 0x9455c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall flood_begun(Halves *self) {   // unless it would end a waterfall: then it is asked about first
    g_repeats_zzzzy++;
    enum : uint32_t { WATERFALLS = 0x174, ASKS = 0x54, BOX = 0x2c3c509, IS_WATERFALL = 2 };
    const uint8_t *const land = (const uint8_t *)&land_made();
    in(self, WATERFALLS) = 0;
    self->each(land, [&](Half &half, uint8_t column, uint8_t row, uint8_t k) {
        if (!half.pool || of(0x942110, half.pool) != IS_WATERFALL) return;
        const uint8_t where[4] = {column, row, k, 0};
        tell(0x942280, self, half.pool, where);
    });
    if (in(self, WATERFALLS)) {
        void *const box = new_box(BOX);
        const Block start = wide_text(""), title = wide_text("");
        const GameTextRef found("Water_FloodResponse_WaterfallPrompt");
        box_asks(box, words_of(found), title, (uint8_t *)self + ASKS, YES_OR_NO, start);
        return 0;
    }
    self->each(land, [&](Half &half, uint8_t, uint8_t, uint8_t) {
        if (half.pool) of(0x93cbe0, &half);
    });
    return 1;
}

// ---- 0x4d0cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall light_added(uint8_t *self, uint32_t kind, int32_t column, int32_t row, uint32_t height, uint32_t looks, void *whose) {   // the paths round it are looked at again
    g_repeats_zzzzy++;
    enum : uint32_t { LIGHTS = 0x94, IS_CHANGED = 0xa4, FIRST_ROOM = 200 };
    struct Light { uint8_t is_there, unknown1[3]; uint32_t kind; int32_t column, row; uint32_t height, looks; uint8_t whose[0x14]; };
    static_assert(sizeof(Light) == 0x2c);
    struct Lights { Light *all; int32_t *free; int32_t many, room; };   // (the numbers that are free come last to first)
    Lights &lights = in<Lights>(self, LIGHTS);
    if (lights.many >= lights.room) tell(0x4d01a0, &lights, lights.room > 0 ? lights.room * 2 : (int32_t)FIRST_ROOM);
    const int32_t which = lights.free[lights.room - lights.many - 1];
    Light &light = lights.all[which];
    light.is_there = 1;
    lights.many++;
    light.kind = kind;
    light.column = column;
    light.row = row;
    light.height = height;
    light.looks = looks;
    forget(light.whose);
    refer(light.whose, of<uint8_t *>(0x805700, whose));
    uint8_t *const land = called<uint8_t *>(0x40a090);
    made_known(land);
    const uint8_t *const squares = in<const uint8_t *>(land, 0x54);
    const auto inside = [](int32_t place, int32_t many) { return at_least(0, at_most(place, many - 1)); };
    const auto from_edge = [](int32_t place, int32_t many) { return at_most(at_least(0, place), many - 1); };
    const int32_t last_row = inside(row + 1, squares[5]), last_column = inside(column + 1, squares[4]);
    const int32_t first_row = from_edge(row - 1, squares[5]), first_column = from_edge(column - 1, squares[4]);
    tell(0x724580, called<void *>(0x40a010), first_column, first_row, last_column, last_row);
    self[IS_CHANGED] = 1;
    return which;
}

// ---- 0x6b2880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall keys_heard(uint8_t *self) {   // each way that they can be held down together: Shift, Ctrl and Alt are on both sides
    g_repeats_zzzzy++;
    enum : uint32_t { KEYS = 0x24, MANY = 0x34, HEARS = 0x38, HEARD = 0x24, CTRL = 0x200001d, RIGHT_CTRL = 0x200006b, SHIFT = 0x200002a, RIGHT_SHIFT = 0x2000036, ALT = 0x2000038, RIGHT_ALT = 0x2000076 };
    if (!in(self, HEARS)) return;
    of(0xbd36c0, in<uint8_t *>(self, HEARS) + HEARD);
    const auto one_of_two = [self](int32_t i, uint32_t &side) -> uint32_t {   // (there is no other side to most)
        const uint32_t key = i < in<int32_t>(self, MANY) ? in(self, KEYS + i * 4) : 0;
        switch (key) {
        case CTRL: case RIGHT_CTRL: return side ? RIGHT_CTRL : CTRL;
        case SHIFT: case RIGHT_SHIFT: return side ? RIGHT_SHIFT : SHIFT;
        case ALT: case RIGHT_ALT: return side ? RIGHT_ALT : ALT;
        }
        side = 1;
        return key;
    };
    for (uint32_t a = 0; a < 2; a++) {
        const uint32_t first = one_of_two(0, a);
        for (uint32_t b = 0; b < 2; b++) {
            const uint32_t second = one_of_two(1, b);
            for (uint32_t c = 0; c < 2; c++) {
                const uint32_t third = one_of_two(2, c);
                for (uint32_t d = 0; d < 2; d++) {
                    const uint32_t fourth = one_of_two(3, d);
                    uint32_t held[5];
                    const uint32_t made = tell(0xbd1940, held, first, second, third, fourth);
                    tell(0xbd34e0, in<uint8_t *>(self, HEARS) + HEARD, made);
                }
            }
        }
    }
}

// ---- 0x77a620 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_gathered(uint8_t *self) {   // those who are gone are forgotten, and another leads when its leader is
    g_repeats_zzzzy++;
    enum : uint32_t { MANY = 0x48, MEMBERS = 0x60, STATE = 0xe4, WAITS = 4, NEAR_MANY = 0x168, LAST_ONE = 0x118, WHERE = 0xf0, IS_NEAR = 0x500, LEADER = 0x4c, FIRST_LEADER = 0x84, KIND = 0x44, IN_A_RIDE = 10, RIDE_OF = 0x6c, RIDE_PART = 0x13064bc };
    enum : uint32_t { IS_STILL = 0x1a0, SPEEDS = 0x1f4, WALKS = 0x400, LINK = 0x15c, ALL = 0x10ef8cc, OBJECT = 0xc, SIZE = 0x14 };
    int32_t &many = in<int32_t>(self, MANY);
    const auto member = [self](int32_t i) { return in<uint8_t *>(self, MEMBERS) + i * SIZE; };
    const auto refers = [](uint8_t *reference) { return has_object(reference + 4); };
    if (in(self, STATE) == WAITS) {
        in(self, NEAR_MANY) = 0;
        for (int32_t i = 0; i < many; i++) {
            uint8_t *const one = part_of(member(i) + 4, MEMBER);
            if (one == in<uint8_t *>(in<void *>(self, LAST_ONE), OBJECT)) continue;
            const bool is_near = !tell<uint8_t>(0x7c6280, one, self + WHERE, 0.0f, 0.5f);
            one[IS_NEAR] = is_near;
            if (is_near) in(self, NEAR_MANY)++;
        }
    }
    for (int32_t i = 0; i < many;) {
        uint8_t *const one = member(i);
        if (refers(one)) {
            i++;
            continue;
        }
        many--;
        refers_as(one, member(many));   // (the last one in its place)
    }
    if (many) {
        if (!refers(self + LEADER)) refers_as(self + LEADER, member(0));
    } else if (refers(self + LEADER)) reference(self, LEADER).let_go();
    if (!refers(self + FIRST_LEADER)) refers_as(self + FIRST_LEADER, self + LEADER);
    if (in(self, KIND) == IN_A_RIDE) tell(0x7426a0, part_of(self + RIDE_OF, RIDE_PART), self);
    if (!self[IS_STILL]) of(0x776da0, self);
    for (int32_t i = 0; i < many; i++) tell(0x7a39a0, self + SPEEDS, ask(part_of(member(i) + 4, MEMBER) + WALKS, 0x78));
    Node *const link = (Node *)(self + LINK), *const first = at<Node *>(ALL);
    Node *&next = in<Node *>(link, 0), *&prev = in<Node *>(link, 4);
    next = in<Node *>(first, 0);
    in<Node *>(in<Node *>(first, 0), 4) = link;
    prev = first;
    in<Node *>(first, 0) = link;
}

// ---- 0xc733a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct EffectKey {   // what an effect is found by: a thing's own number for it and the pass
    uint32_t words[3];
    EffectKey(const uint32_t &effect, const uint32_t &pass) {
        const char unused = 0, *const u = &unused;
        typedef const char *U;
        typedef void(__thiscall * Make)(EffectKey *, const uint32_t *, const uint32_t *, U, U, U, U, U, U, U, U, U, U, U, U, U, U);
        ((Make)0xc73150)(this, &effect, &pass, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    }
};
struct Matrix { float words[16]; };
void __thiscall list_drawn(uint8_t *self, uint32_t pass, const Matrix *view, const Matrix *shown, uint32_t *list) {   // each thing in it from where it is; it is empty then
    g_repeats_zzzzy++;
    enum : uint32_t { PASS = 0x6a4, SEEN_FROM = 0x680, DEVICE = 0x24c, EFFECTS = 0x500, MATERIAL = 0x688, SET_PLACE = 0xb0 / 4, WORLD = 0x100, VIEW = 2, SHOWN = 3 };
    struct From { Matrix place, view, shown; };
    struct Shape { uint32_t table; uint16_t holders; };
    struct Drawn { uint32_t unknown0[3]; Shape *shape; From *from; uint32_t effect; };
    const uint32_t pass_before = in(self, PASS);
    in(self, PASS) = 1u << pass;
    const From *last = nullptr;
    for (const Listed *one = or_none((Listed *)list[0]); one; one = or_none(one->next)) {
        Drawn *const drawn = (Drawn *)one->its;
        if (drawn->from != last) {
            in(self, SEEN_FROM) = ~0u;
            From *const from = drawn->from;
            from->view = *view;
            from->shown = *shown;
            last = from;
            const auto set = [self](uint32_t which, const Matrix *matrix) {
                void *const device = in<void *>(self, DEVICE);
                in<uint32_t(__stdcall **)(void *, uint32_t, const Matrix *)>(device, 0)[SET_PLACE](device, which, matrix);
            };
            set(WORLD, &from->place);
            set(VIEW, &from->view);
            set(SHOWN, &from->shown);
        }
        const uint32_t its_pass = in(self, PASS);
        const EffectKey key(drawn->effect, its_pass);
        ask(self, 0xb0, in(self, EFFECTS), &key);
        tell(0xc6f8e0, self, drawn->shape, self + MATERIAL);
        if (!--drawn->shape->holders) ask(drawn->shape, 4);
    }
    list[0] = (uint32_t)(uintptr_t)&list[3];
    list[3] = 0;
    list[1] = 0;
    list[4] = (uint32_t)(uintptr_t)list;
    in(self, PASS) = pass_before;
}

// ---- 0xc1ef70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall box_seen(void *self, const float *from, const float *to) {   // whether any side of it is (the near one is looked at twice, the far one never)
    g_repeats_zzzzy++;
    struct alignas(16) Corner { float x, y, z, w; };
    struct Sides { Corner corners[4]; };
    enum : uint32_t { ANY_SEEN = 0x1c, MANY = 4 };
    const float a = from[0], b = from[1], c = from[2], d = to[0], e = to[1], f = to[2], ANY = 0x1.fffffep127f;
    const Sides sides[] = {
        {{{a, b, c, ANY}, {a, b, f, ANY}, {d, b, f, ANY}, {d, b, c, ANY}}}, {{{a, e, c, ANY}, {a, e, f, ANY}, {d, e, f, ANY}, {d, e, c, ANY}}},
        {{{a, b, c, ANY}, {a, b, f, ANY}, {a, e, f, ANY}, {a, e, c, ANY}}}, {{{d, b, c, ANY}, {d, b, f, ANY}, {d, e, f, ANY}, {d, e, c, ANY}}},
        {{{a, b, c, ANY}, {d, b, c, ANY}, {d, e, c, ANY}, {a, e, c, ANY}}}, {{{a, b, c, ANY}, {d, b, c, ANY}, {d, e, c, ANY}, {a, e, c, ANY}}},
    };
    for (const Sides &side : sides)
        if (ask<uint8_t>(self, ANY_SEEN, side.corners, (uint32_t)MANY)) return 1;
    return 0;
}

// ---- 0x7ffdf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Saved {   // what is read from: a part of it at a time
    uint32_t unknown0;
    int32_t at, first, end;
    uint32_t unknown10;
    uint8_t held[1];
    bool read(uint32_t &to) {
        if (at < first || at + 4 > end) return tell<uint8_t>(0x809210, this, &to, 4u) != 0;
        to = in(held, at - first);
        at += 4;
        return true;
    }
};
static_assert(offsetof(Saved, held) == 0x14);
uint8_t *__thiscall things_read(uint8_t *self, Saved *from) {   // the kinds that things can have, then the classes of them, then each thing by the number of its class
    g_repeats_zzzzy++;
    enum : uint32_t { CLASSES = 0x18, REST = 0x20, THINGS = 0x38, NUMBER = 0x18 };
    static const uint32_t KINDS[] = {0x7fd9d0, 0x7ff8a0, 0x7fe640, 0x7fe9a0, 0x7fe7d0, 0x7ff5d0, 0x7ff4e0, 0x7fec50, 0x7ffd20, 0x7ff060, 0x7fd800, 0x7fd5b0, 0x7ff7b0, 0x7ff6c0};
    of(0x7fc020, self);
    in(self, CLASSES) = in(self, CLASSES + 4) = 0;
    of(0x7fd440, self + REST);
    in(self, THINGS) = in(self, THINGS + 4) = 0;
    for (const uint32_t one : KINDS) {
        void *const kind = called<void *>(one);
        const uint32_t number = in(kind, NUMBER);
        tell(0x7fbe30, self, &number, &kind);
    }
    uint32_t many = 0;
    from->read(many);
    tell(0x7fb870, self + CLASSES, many);
    for (int32_t i = 0; i < (int32_t)many; i++) {
        void *const room = memory(0xc);
        void *const its = room ? tell<void *>(0x7fc100, room, from, self) : nullptr;
        in<void **>(self, CLASSES)[i] = its;
    }
    many = 0;
    from->read(many);
    tell(0x7fb7c0, self + THINGS, many);
    struct Held {
        uint32_t words[3];
        Held() { of(0x807d00, this); }
        Held(const Held &) = delete;
        ~Held() { of(0x807d20, this); }
    } held;
    uint32_t which;
    for (int32_t i = 0; i < (int32_t)many; i++) {
        uint32_t &thing = in<uint32_t *>(self, THINGS)[i];
        if (from->read(which)) thing = tell(0x7fbb50, in<void **>(self, CLASSES)[which], from, &held, self + REST);
        else in<uint32_t *>(self, THINGS)[i] = 0;
    }
    return self;
}

// ---- 0x7096e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall edges_looked_at(uint8_t *self, int32_t from_column, int32_t from_row, int32_t to_column, int32_t to_row) {   // a line round what is the park's, where no path goes on
    g_repeats_zzzzy++;
    enum : uint32_t { SHOWN = 0x18, LINES = 0xc, LAND = 0x40a090, PATHS = 0x40a010, FLAGS = 0x12, SQUARE_SIZE = 0x18, IS_OURS = 2, IS_SOLD = 4 };
    enum Side : uint32_t { WEST, SOUTH, EAST, NORTH };
    if (!other<DISPLAY>(self, SHOWN)) return;
    uint8_t *const land = called<uint8_t *>(LAND);
    made_known(land);
    const uint8_t *const squares = in<const uint8_t *>(land, 0x54);
    const int32_t wide = squares[4], deep = squares[5];
    from_column = at_least(from_column, 0);
    from_row = at_least(from_row, 0);
    to_column = at_most(to_column, wide);
    to_row = at_most(to_row, deep);
    const auto is_ours = [squares](int32_t column, int32_t row) {
        const uint8_t flags = in<const uint8_t *>((void *)squares, 0x24)[(squares[4] * (uint8_t)row + (uint8_t)column) * SQUARE_SIZE + FLAGS];
        return flags & IS_OURS && !(flags & IS_SOLD);
    };
    const auto has_path = [](int32_t column, int32_t row) { return tell(0x71b4a0, called<void *>(PATHS), column, row) != 0; };
    for (int32_t column = from_column; column < to_column; column++)
        for (int32_t row = from_row; row < to_row; row++) {
            if (is_ours(column, row)) {
                const bool is_path = has_path(column, row);
                const auto looked_at = [&](Side side, bool is_inside, int32_t x, int32_t y) {
                    const bool goes_on = is_inside && (is_ours(x, y) || (is_path && has_path(x, y)));
                    tell(goes_on ? 0x709670 : 0x709590, self, column, row, (uint32_t)side);
                };
                looked_at(WEST, column != 0, column - 1, row);
                looked_at(EAST, column != wide - 1, column + 1, row);
                looked_at(SOUTH, row != deep - 1, column, row + 1);
                looked_at(NORTH, row != 0, column, row - 1);
                continue;
            }
            static const Side ALL_SIDES[] = {WEST, EAST, SOUTH, NORTH};
            for (const Side side : ALL_SIDES) {
                const struct { int32_t row, column; uint32_t side, last; } key = {row, column, side, ~0u};
                uint8_t *const line = tell<uint8_t *>(0xbe82b0, self + LINES, &key);
                if (!line) continue;
                of(0x42e8b0, in<void *>(line, 0xc));
                tell(0xbe8230, self + LINES, &key, 0u);
                destroyed(line);
            }
        }
}

// ---- 0x9ab5d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall list_window_ended(uint8_t *self) {   // none of those that were in it is shown any more
    g_repeats_zzzzy++;
    static const uint32_t TABLES[][2] = {{0, 0xf82898}, {4, 0xf82880}, {0xd4, 0xf82878}, {0xdc, 0xf82864}};
    enum : uint32_t { SHOWN = 0x1341408, THEIRS = 0xc, THEIRS_MANY = 0x10, WHICH = 0x18, ROW = 0xe0, NAME = 0x110 };
    tables_set(self, TABLES);
    void *const shown = at<void *>(SHOWN);
    in(shown, WHICH) = 0;
    for (int32_t i = 0; i < in<int32_t>(shown, THEIRS_MANY); i++) in(in<void **>(shown, THEIRS)[i], ROW) = 0;
    all_deleted(self, 0xf0);
    all_deleted(self, 0xf8);
    all_deleted(self, 0x120);
    deleted_all(self, {0x104, 0x108, 0x10c, 0xec, 0xe8, 0x11c});
    freed_at(self, 0x120);
    let_go(in<Block>(self, NAME));
    freed_at(self, 0xf8);
    freed_at(self, 0xf0);
    of(0x6835a0, self + 0xdc);
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0xa1e230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall name_looked_at(uint8_t *self, uint8_t *thing) {   // whether its name begins as one of those that are waited for
    g_repeats_zzzzy++;
    enum : uint32_t { NAME = 0x20, IS_WAITING = 0xa4, WAITS_FOR = 0x84, OTHERS = 0x88, ITS = 8, NAMES = 0x24, BY_NAME = 1 };
    struct Waited { uint32_t how; Block name; };
    if (!self[IS_WAITING] || !in(self, WAITS_FOR)) return;
    const auto begins_with = [thing](const Block &with) {
        Text beginning;
        return is_same(*(const Text *)part_of_text(in<Block>(thing, NAME), &beginning.block, 0, with->length), *(const Text *)&with);
    };
    bool is_found = false;
    for (const Listed *one = or_none(in<Listed *>(in<void *>(in<void *>(self, WAITS_FOR), ITS), NAMES)); one; one = or_none(one->next)) {
        const Waited *const waited = (const Waited *)one->its;
        if (waited->how != BY_NAME || !begins_with(waited->name)) continue;
        tell(0xa1e060, self, 0u);
        is_found = true;
    }
    if (is_found) return;
    for (const Listed *one = or_none(in<Listed *>(self, OTHERS)); one; one = or_none(one->next))
        if (begins_with(*(const Block *)one->its)) tell(0xa1cf10, self, thing, 0u);
}

// ---- 0xc4e710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Vertices {   // what each vertex of a kind of model is made of, for the card: two layouts, with and without the last part
    uint32_t table, kind, size, first[3], second[3], also[2];
    uint16_t layout, whole_layout;
};
struct VertexParts { const struct { uint8_t kind, form, which, unused; } *all; const Block *names; int32_t many; };
Vertices *__thiscall vertices_made(Vertices *self, void *layouts, uint32_t kind, uint32_t size, const uint32_t *first, const uint32_t *second, const uint32_t *also, const VertexParts *parts) {
    g_repeats_zzzzy++;
    enum : uint32_t { MADER = 0xc4e120, TABLE = 0xfb7160, FIRST_NAME = 0x13e6ba8, LAST_NAME = 0x13e6ba4, NAME_MADE = 0x448170, NAME_ENDED = 0x403de0, FIRST_KIND = 3, LAST_FORM = 11 };
    self->kind = kind;
    self->size = size;
    for (uint32_t i = 0; i < 3; i++) self->first[i] = first[i];
    for (uint32_t i = 0; i < 3; i++) self->second[i] = second[i];
    self->table = TABLE;
    self->also[0] = also[0];
    self->also[1] = also[1];
    const uint32_t many = parts->many, all = many + 2;
    Block *const names = (Block *)many_made(sizeof(Block), all, NAME_MADE, NAME_ENDED);
    uint32_t *const kinds = (uint32_t *)room_for_many(all * 4), *const forms = (uint32_t *)room_for_many(all * 4), *const which = (uint32_t *)room_for_many(all * 4);
    const auto set = [&](uint32_t i, const Block &name, uint32_t its_kind, uint32_t form, uint32_t its_which) {
        text_shared(names[i], name);
        kinds[i] = its_kind;
        forms[i] = form;
        which[i] = its_which;
    };
    set(0, at<Block>(FIRST_NAME), FIRST_KIND, 0, 0);
    for (uint32_t i = 0; i < many; i++) set(i + 1, parts->names[i], parts->all[i].kind, parts->all[i].form, parts->all[i].which);
    set(many + 1, at<Block>(LAST_NAME), 0, LAST_FORM, 0);
    self->layout = (uint16_t)tell(MADER, layouts, names, kinds, forms, which, many + 1);
    self->whole_layout = (uint16_t)tell(MADER, layouts, names, kinds, forms, which, all);
    uint32_t *const counted = (uint32_t *)names - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(names, sizeof(Block), counted[0], NAME_ENDED);
    freed(counted);
    freed(kinds);
    freed(forms);
    freed(which);
    return self;
}

// ---- 0xa929f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall day_drawn(uint8_t *self, uint32_t) {   // a picture of a ride's day by day: another one once the time is another
    g_repeats_zzzzy++;
    enum : uint32_t { NOW = 0x13cdf88, WANTED = 0x13cdf8c, WANTED_BEFORE = 0x13cdf90, PICTURES = 0x13cdfe4, FLAGS = 0x10f24fc, FIRST_TIME = 0x10f2500, ONES_OWN_TIME = 0x12f56d8, RIDES = 0x436100, IS_FIXED = 2 };
    enum : uint32_t { IS_PART = 0xed, IS_CHOSEN = 0xbc, IS_HELD = 0xb8, CHOSEN = 0xc4, PICTURE = 0x74, WIDE = 0xcc, HIGH = 0xcd, RIDE = 0x20, KIND = 0x1c, COLOUR = 0x24, OTHER = 0x28, PLACE = 0xf4, SHOWN = 0xfc, CORNERS = 0x38 };
    if (!self[IS_PART]) {
        const uint32_t before = at(NOW);
        if (at(WANTED) != at(WANTED_BEFORE)) at(NOW) = at(WANTED);
        if (self[IS_CHOSEN] && !self[IS_HELD]) {
            if (at<uint8_t>(FLAGS) & IS_FIXED) at(NOW) = in(self, CHOSEN);
            self[IS_CHOSEN] = 0;
        }
        if (in<int8_t>(self, (uint32_t)-0x10) && !self[IS_CHOSEN]) at(NOW) = at(ONES_OWN_TIME);
        if (before != at(NOW)) {
            const auto wide = [self] { return (uint32_t)self[WIDE]; };
            const auto high = [self] { return (uint32_t)self[HIGH]; };
            if (in(self, PICTURE)) {
                tell(0xabff60, in<void *>(self, PICTURE), wide(), high(), wide(), high());
                tell(0xac0a50, in<void *>(self, PICTURE), 0u, wide(), high(), wide(), high());
                of(0x8dd710, called<void *>(RIDES));
            }
            in(self, PICTURE) = tell(0xa9f290, at<void *>(PICTURES), at(NOW));
            if (in<int32_t>(self, RIDE) >= 0) {
                if (in(self, KIND) == 2 || in(self, KIND) == 3) {
                    uint32_t days[6];
                    const uint32_t now = at(NOW);
                    tell(0x843920, days, wide(), high(), wide(), high(), now - at(FIRST_TIME), now);
                    const uint32_t since = at(NOW) - at(FIRST_TIME);
                    tell(0x8dee80, called<void *>(RIDES), days, since, 0u);
                }
                uint32_t place[3];
                ask(in<uint8_t *>(self, PLACE) + 0x10, 4, place, 0u);
                const uint32_t flags = at(FLAGS);
                const auto is_set = [flags](uint32_t bit) { return flags >> bit & 0xffffff01; };
                tell(0xac2830, in<void *>(self, PICTURE), in(self, OTHER), at(FIRST_TIME), in(self, RIDE), wide(), high(), is_set(0), is_set(2), is_set(3), in(self, COLOUR), place);
            }
        }
    }
    in(self, SHOWN) = 0;
    if (void *const picture = in<void *>(self, PICTURE)) {
        uint32_t left = self[WIDE], top = self[HIGH], right = left, bottom = top;
        if (self[IS_PART]) {
            const uint8_t *const corners = self + CORNERS;
            left = at_most(corners[0], corners[2]), right = at_least(corners[0], corners[2]);
            top = at_most(corners[1], corners[3]), bottom = at_least(corners[1], corners[3]);
        }
        in(self, SHOWN) = tell(0xabd790, picture, left, top, right, bottom);
    }
    at(WANTED) = at(WANTED_BEFORE) = at(NOW);
}

// ---- 0x676e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall rides_window_ended(uint8_t *self) {
    g_repeats_zzzzy++;
    static const uint32_t TABLES[][2] = {{0, 0xf500a8}, {4, 0xf50094}, {0xd4, 0xf50090}, {0xe8, 0xf5007c}};
    enum : uint32_t { WATCHED = 0x148, WATCHED_MANY = 0x14c, WATCHES = 4, ROWS = 0xf0, THE_ONE = 0x12f8194, NAME = 0x13c };
    tables_set(self, TABLES);
    while (in(self, WATCHED_MANY)) {   // (the last takes the first one's place)
        void **const all = in<void **>(self, WATCHED);
        void *const one = all[0];
        const int32_t many = in<int32_t>(self, WATCHED_MANY);
        if (many > 0) {
            all[0] = all[many - 1];
            in(one, WATCHES) = 0;
            tell(0x6719e0, self + WATCHED, in(self, WATCHED_MANY) - 1);
        }
    }
    const auto rows_deleted = [self] {   // (each takes itself out of the list)
        while (const Listed *const row = or_none(in<Listed *>(self, ROWS))) deleted(row->its);
    };
    rows_deleted();
    of(0x672080, self);
    deleted_all(self, {0x10c, 0x108, 0x134, 0x12c, 0x130, 0x110, 0x114, 0x144});
    if (at<void *>(THE_ONE) == self) at(THE_ONE) = 0;
    freed_at(self, WATCHED);
    let_go(in<Block>(self, NAME));
    freed_at(self, 0x124);
    freed_at(self, 0x11c);
    of(0x6835a0, self + 0xe8);
    rows_deleted();
    of(0x4676d0, self);
}

// ---- 0x745e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall look_chosen(uint8_t *self, int32_t part, uint32_t) {   // of a part of a ride: its name, and a box for each colour that it has
    g_repeats_zzzzy++;
    enum : uint32_t { PARTS = 0x114, PART_SIZE = 0x4c, WHICH = 0x38, BOXES = 0x44, BOXES_MANY = 0x48, KEPT = 0x3ec, FIRST_KEPT = 0xda, KEPT_SIZE = 0x10, LOOKS = 0xd94, SHOWN = 0xe4, NAMES = 0xc, COLOURS = 0x20, CHANGED = 0xe4, IS_SEEN = 6, COLOURS_MANY = 0xf };
    struct Look { uint32_t unknown0[5]; const uint8_t *about; const char *name; };
    static_assert(sizeof(Look) == 0x1c);
    uint8_t *const its = self + PARTS + part * PART_SIZE;
    uint8_t *const kept = in<uint8_t *>(self, KEPT) + part * KEPT_SIZE;
    in(kept, FIRST_KEPT * KEPT_SIZE) = in(its, WHICH);
    const char *const name = in<const Look *>(kept, LOOKS)[in(its, WHICH)].name;
    Block &shown = in<Block>(in<uint8_t *>(self, SHOWN) + part * 4, NAMES);
    let_go(shown);
    shown = name ? wide_text(name) : no_wide_text();
    const int32_t many = in<const Look *>(kept, LOOKS)[in(its, WHICH)].about[COLOURS_MANY], before = in<int32_t>(its, BOXES_MANY);
    void **const &boxes = in<void **>(its, BOXES);
    for (int32_t i = many; i < before; i++) deleted(boxes[i]);
    tell(0x745c80, its + BOXES, many);
    const auto shows = [&](int32_t i) { tell(0x6abd60, boxes[i], in<uint8_t *>(self, SHOWN) + part * 4 + COLOURS, 1u << i); };
    for (int32_t i = 0; i < before && i < many; i++) shows(i);
    for (int32_t i = before; i < many; i++) {
        void *const room = memory(0x144);
        void *const box = room ? tell<void *>(0x6abd90, room, 0u, 0u) : nullptr;
        boxes[i] = box;
        shows(i);
        tell(0x6b1330, boxes[i], (uint32_t)IS_SEEN, self);
    }
    ask(self, CHANGED);
}

// ---- 0x9d7200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall own_name_found(Block *name) {   // "Coaster2", when there is a "Coaster" already
    g_repeats_zzzzy++;
    enum : uint32_t { RIDES = 0x10f0ce8, NEXT = 0x74, NUMBERS_END = 0x80 };
    for (int32_t number = 1; number < (int32_t)NUMBERS_END; number++) {
        Text wanted(*name);
        wanted.block->holders++;
        if (number > 1) {
            uint16_t letters[16];
            ((int(__cdecl *)(uint16_t *, const char *, int32_t))0xbcfe60)(letters, "%d", number);
            const Text its(wide_text(letters));
            added(wanted.block, its.block);
        }
        const Listed *one = or_none(at<Listed *>(RIDES));
        for (; one && one->its; one = or_none(in<Listed *>(one->its, NEXT)))
            if (is_same(wanted, *of<const Text *>(0x98da70, one->its))) break;
        if (one && one->its) continue;
        text_shared(*name, wanted.block);
        return;
    }
}

// ---- 0x9124d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Corner3 { float x, y, z; };
struct Split {   // a model that has more corners than the card can count, in as many parts as it takes
    uint32_t given[4], *parts;
    int32_t parts_many;
    uint32_t *more;
    int32_t more_many;
};
struct Buffer {   // the card's own room, let go of when no one holds it
    uint32_t table;
    uint16_t holders;
    void ended() { if (!--holders) ask(this, 0, 1u); }
};
Split *__thiscall model_split(Split *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, const uint32_t *more, int32_t more_many, const Corner3 *corners, const int32_t *all, int32_t corners_many, int32_t many) {
    g_repeats_zzzzy++;
    enum : int32_t { MOST = 0xff80, SHARED = 0x10 };
    self->given[0] = a, self->given[1] = b, self->given[2] = c, self->given[3] = d;
    self->more = (uint32_t *)room_for_many(more_many * 4);
    self->more_many = more_many;
    memcpy(self->more, more, more_many * 4);
    const uint32_t bytes = ((corners_many + MOST - 1) / MOST + 1) * 4;
    self->parts = (uint32_t *)room_for_many(bytes);
    memset(self->parts, 0, bytes);
    self->parts_many = 0;
    int32_t first = 0;
    for (const int32_t *from = all, *const end = all + many; from < end; first -= SHARED) {
        const int32_t limit = at_most(corners_many, first + MOST);
        int32_t lowest = limit - 1, highest = first;
        const int32_t *to = from;
        while (to[0] < limit && to[1] < limit && to[2] < limit) {   // (the most that keep within it)
            lowest = at_most(lowest, at_most(to[0], at_most(to[1], to[2])));
            highest = at_least(highest, at_least(to[0], at_least(to[1], to[2])));
            to += 3;
            if (to - all >= many) break;
        }
        const int32_t its_corners = highest - lowest + 1, its_many = to - from;
        Buffer *const places = ((Buffer *(__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(its_corners, 1, 0);
        if (void *const room = ask<void *>(places, 8, 0u, its_corners, 0u)) memcpy(room, corners + lowest, its_corners * sizeof(Corner3));
        ask(places, 0xc);
        Buffer *const numbers = ((Buffer *(__fastcall *)(int32_t, uint32_t))0xbffb60)(its_many, 0);
        if (uint16_t *const room = ask<uint16_t *>(numbers, 8, 0u, its_many, 0u))
            for (int32_t i = 0; i < its_many; i++) room[i] = (uint16_t)(from[i] - lowest);
        ask(numbers, 0xc);
        self->parts[self->parts_many] = ((uint32_t(__fastcall *)(uint32_t, void *, void *, float, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, places, numbers, 2.0f, 0, 0, 0, 0, 0, 0);
        self->parts_many++;
        places->ended();
        numbers->ended();
        from += its_many;
        first = highest;
    }
    return self;
}

// ---- 0xbe6d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall drawn_on_made(uint8_t *self, uint32_t how, uint32_t size, int32_t form, uint8_t is_plain, uint32_t kind, int32_t many, int32_t frames, uint32_t rate) {   // textures to draw on, some layers of them with a few of each
    g_repeats_zzzzy++;
    enum : uint32_t { ROOM = 0x24, SHOWN = 0x28, HOW = 0x2c, MANY = 0x30, LAYERS = 0x34, HELD = 0x38, PLAYED = 0x3c, PLAYED_FROM = 0x40, A_LAYER = 7, EMPTY = 0xffff, PLAIN = 0x20 };
    struct Layer { void **all; uint32_t many, rate; };
    struct Said { uint16_t kind; Layer **its; };
    {
        using E = uint32_t;
        const E e = EMPTY;
        ((void(__thiscall *)(void *, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E, E))0x416110)(self, e, e, e, e, e, e, e, e, e, e, e, e, e, e, e, e);
    }
    in(self, SHOWN) = 0;
    in(self, HOW) = how;
    in(self, PLAYED) = in(self, PLAYED_FROM) = 0;
    const uint16_t &layers = in<uint16_t>(self, MANY);
    in<uint16_t>(self, MANY) = (uint16_t)at_least(1, many);
    in<void *>(self, LAYERS) = room_for_many(layers * 4);
    for (uint32_t i = 0; i < layers; i++) tell(0x413e40, self, (uint32_t)A_LAYER);
    uint8_t **held = nullptr;
    if (layers) {
        held = (uint8_t **)room_for_many(in(self, ROOM));
        held[0] = self;
    }
    in<void *>(self, HELD) = held;
    for (uint32_t i = 0; i < layers; i++) {
        const uint32_t its_many = at_least(1, frames);
        Layer *const layer = (Layer *)memory(sizeof(Layer));
        if (layer) {
            void **const all = (void **)room_for_many(its_many * 4);
            *layer = {all, its_many, rate};
            if (all) memset(all, 0, its_many * 4);
        }
        in<Layer **>(self, LAYERS)[i] = layer;
        for (uint32_t k = 0; k < its_many; k++) {
            const uint32_t side = 1u << size;
            void *const texture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(form == PLAIN ? 2 : 4, side, side, !is_plain, kind, 1);
            in<Layer **>(self, LAYERS)[i]->all[k] = texture;
            if (!texture) continue;
            ask(texture, 0x48);
            ask(texture, 0x4c);
        }
        const Said said = {A_LAYER, in<Layer **>(self, LAYERS) + i};
        tell(0xbe63b0, in<void *>(self, HELD), i, &said);
    }
    return self;
}

// ---- 0x461650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall words_drawn(uint8_t *self) {   // words on a texture, twice as high as it is wide: what stood there before stays below
    g_repeats_zzzzy++;
    enum : uint32_t { WIDE = 0x28, HIGH = 0x2c, IS_STALE = 0x34, MAY_BE = 0x35, TEXTURE = 0x38, WORDS = 0x40, MANY = 0x44, IS_KEPT = 0x4d, WHICH = 0x50, FILE = 0x54, FILE_SIZE = 0x58, IS_FROM_FILE = 0x5c, SAID = 0x1106e38, FORM = 0x15 };
    enum : int32_t { MOST = 0x800 };
    enum : uint32_t { GONE = 0x4c, HELD = 0x18, HELD_NO_MORE = 0x1c, SET = 0x20, ITS_WIDE = 0x34, ITS_HIGH = 0x38 };
    struct Bits { uint32_t row; uint8_t *all; };
    struct Shown { uint32_t unknown0[2], form, unknown0c[5], wide, high; uint8_t *bits; uint32_t row, unknown30[2]; };
    static_assert(offsetof(Shown, wide) == 0x20 && offsetof(Shown, bits) == 0x28);
    void *&texture = in<void *>(self, TEXTURE);
    const int32_t wide = in<int32_t>(self, WIDE), high = in<int32_t>(self, HIGH);
    if (!self[MAY_BE] || wide > MOST || high > MOST || wide < 0 || high < 0) return nullptr;
    if (!self[IS_STALE]) return texture;
    self[IS_STALE] = 0;
    const auto gone = [&]() -> void * {
        if (texture) ask(texture, GONE);
        texture = nullptr;
        return nullptr;
    };
    Bits bits;
    if (!texture) {
        texture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(2, wide, high * 2, 5, 0, 1);
        if (!texture) return nullptr;
        ask(texture, HELD, &bits, 0u, 0u, 2u);
        if (!bits.all) return gone();
        memset(bits.all, 0, ask(texture, ITS_HIGH) * bits.row);
        ask(texture, HELD_NO_MORE);
    }
    const int32_t many = in<int32_t>(self, MANY);
    if (in<int32_t>(self, WHICH) >= many) in(self, WHICH) = 0;
    if (!many) return texture;
    ask(texture, HELD, &bits, 0u, 0u, 2u);
    if (!bits.all) return gone();
    Shown shown;
    of(0x41f910, &shown);
    shown.bits = bits.all;
    shown.row = bits.row;
    shown.wide = ask(texture, ITS_WIDE);
    shown.high = ask(texture, ITS_HIGH) / 2;
    shown.form = FORM;
    const uint32_t half = ask(texture, ITS_HIGH) * bits.row / 2;
    if (!self[IS_KEPT]) memcpy(bits.all + half, bits.all, half);
    memset(bits.all, 0, half);
    Text path(no_wide_text());
    tell(0x45fe30, at<void *>(SAID), in<uint32_t *>(self, WORDS) + in(self, WHICH), &path.block);
    uint32_t area[4] = {0, 0, ask(texture, ITS_WIDE), 0};
    area[3] = ask(texture, ITS_HIGH) / 2;
    const uint32_t went_wrong = ((uint32_t(__stdcall *)(Shown *, uint32_t, const uint32_t *, const char *, uint32_t, uint32_t, uint32_t, uint32_t))0xcf478b)(&shown, 0, area, letters_of(path.block), 0, 4, 0, 0);
    ask(texture, HELD_NO_MORE);
    if (went_wrong) {   // (it may be a film)
        struct Film {
            uint32_t words[11];
            Film() { of(0x445fb0, this); }
            Film(const Film &) = delete;
            ~Film() { of(0x421120, this); }
        } film;
        uint32_t other_film, wide_of_it, high_of_it;
        of(0x46aa80, &other_film);
        const auto is_shown_by = [&](uint32_t opener, void *with) {
            void *const shown_on = texture;
            const uint32_t its_high = ask(shown_on, ITS_HIGH) / 2, its_wide = ask(shown_on, ITS_WIDE);
            return tell<uint8_t>(opener, with, &path.block, texture, its_wide, its_high, self + FILE, &wide_of_it, &high_of_it, 0u, 0u) != 0;
        };
        if (!is_shown_by(0x445eb0, &film) && !is_shown_by(0x46aa90, &other_film)) return gone();
        self[IS_FROM_FILE] = 1;
    } else {
        freed_at(self, FILE);
        in(self, FILE_SIZE) = 0;
    }
    ask(texture, SET, 0u);
    return texture;
}

// ---- 0xbe5fd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall file_opened(uint8_t *self, const Block *name, uint32_t how) {   // those who listen are told how that went
    g_repeats_zzzzy++;
    enum : uint32_t { IS_OPEN = 0xc, IS_OURS = 0xd, LOCK = 0xe, LOCKS = 0x10f2ce0, NAMES = 0x10f2ce8, LISTENERS = 0x13d0e90, ARE_TOLD = 0x10f2cd8, IS_CLOSED_AT_END = 0x13d0e95, NOT_TOLD_OF = 0x13d0e98, WENT_WRONG = 2 };
    enum How : uint32_t { READ, WRITTEN, ADDED_TO, CHANGED, A_NEW_ONE };
    struct Pair { uint32_t one, other; };
    in(self, 4) = 0xf270d4;
    in(self, 8) = ~0u;
    self[IS_OPEN] = 1;
    self[IS_OURS] = 0;
    {
        Pair key;
        ((void(__fastcall *)(Pair *, uint32_t))0xbcde60)(&key, LOCKS);
        tell(0xbcdf40, self + LOCK, key);
    }
    Text path(*name);
    path.block->holders++;
    if (how == A_NEW_ONE) {
        {
            Text made;
            text_shared(path.block, *((const Block *(__fastcall *)(Block *, const Block *))0xbe53c0)(&made.block, &path.block));
        }
        how = CHANGED;
        tell(0xbe4cd0, &at(NAMES), name, &path.block);
    }
    void *file = memory(0xc);
    if (file) file = tell<void *>(0xc56fb0, file, &path.block, how <= CHANGED ? how : ~0u, 0u, 0u, 1u, 0u);
    in<void *>(self, 0) = file;
    of(0xc569b0, file);
    const int32_t where = tell<int32_t>(0xbcf690, (void *)name, &at(NOT_TOLD_OF), -1);
    if (where != (int32_t)((*name)->length - at<Block>(NOT_TOLD_OF)->length)) {
        file = in<void *>(self, 0);
        const bool is_there = file && !(in(in<void *>(file, 8), 0x10) & WENT_WRONG);
        Node *const *const all = at<Node *const *>(LISTENERS);
        if (all && at<uint8_t>(ARE_TOLD)) each_value(*all, [&](uint8_t *listener) { ask(listener, is_there ? 8 : 4, self, name, how); });
    }
    if (!at<uint8_t>(IS_CLOSED_AT_END)) {
        Pair thread;
        of(0xc1a890, &thread);
        if (thread.other != ~0u) {
            const Pair its = {0xf270d4, thread.other};
            ((void(__stdcall *)(Pair))0xbf9c80)(its);
        }
        at<uint8_t>(IS_CLOSED_AT_END) = 1;
    }
    return self;
}

// ---- 0xcb73d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mesh_read(uint8_t *self, void *from, int32_t size) {   // or, when it is there already, looked at beside what the file has
    g_repeats_zzzzy++;
    enum : uint32_t { VERSION = 0xb6, VERSION_NOW = 0x13e6f68, READ_MANY = 0x13e6f6c, SMALL = 0x6c, SMALL_MANY = 0x44, SMALL_SIZE = 0x18, LARGE = 0x70, LARGE_MANY = 0x50, LARGE_SIZE = 0x50 };
    enum : uint32_t { NAMED = 0x84, NAMED_MANY = 0x80, WORDS = 0x8c, WORDS_MANY = 0x88, NUMBERS = 0x94, NUMBERS_MANY = 0x90, SHORT = 0xa8, SHORT_MANY = 0xa4 };
    struct Named { char *words; uint32_t more[3]; };
    const auto read = [from](void *to, uint32_t bytes) { tell(0xbe5020, from, to, bytes); };
    if (in(self, SMALL) || in(self, LARGE)) {
        struct Copy {
            uint32_t words[5];
            Copy() { of(0xc31000, this), words[0] = 0xfa59e8; }
            Copy(const Copy &) = delete;
            ~Copy() { of(0xc31280, this); }
        } copy;
        struct Beside {
            uint32_t words[8];
            Beside(void *file, Copy &with) { tell(0xc30260, this, file, &with, 0u); }
            Beside(const Beside &) = delete;
            ~Beside() { of(0xc30c80, this); }
        } beside(from, copy);
        of(0xc30b60, &copy);
        tell(0xcb7140, self, &beside, size);
        tell(0xcb7230, self, &copy);
        of(0xc30b70, &copy);
        return;
    }
    read(self + VERSION, 2);
    if (in<uint16_t>(self, VERSION) != at(VERSION_NOW)) {   // (made by another: gone past)
        tell(0xbe4090, from, of<int32_t>(0xbe40b0, from) + size - 2);
        return;
    }
    at(READ_MANY)++;
    in<void *>(self, SMALL) = many_made(SMALL_SIZE, in(self, SMALL_MANY), 0xcb57f0, 0xcb5810);
    in<void *>(self, LARGE) = many_made(LARGE_SIZE, in(self, LARGE_MANY), 0xcb5e00, 0xcb72e0);
    uint32_t unused;
    read(&unused, 4);
    read(self + NUMBERS_MANY, 4);
    read(self + SHORT_MANY, 4);
    tell(0xcb6270, self, in(self, NAMED_MANY), in(self, WORDS_MANY), in(self, NUMBERS_MANY), in(self, SHORT_MANY));
    read(in<void *>(self, SHORT), in(self, SHORT_MANY) * 2);
    const auto words_read = [&](auto &&where) {   // (how many letters comes first)
        uint8_t many;
        read(&many, 1);
        where() = (char *)room_for_many(many);
        read(where(), many);
    };
    for (int32_t i = 0; i < in<int32_t>(self, NAMED_MANY); i++) {
        read(in<Named *>(self, NAMED) + i, sizeof(Named));
        words_read([&]() -> char *& { return in<Named *>(self, NAMED)[i].words; });
    }
    for (int32_t i = 0; i < in<int32_t>(self, WORDS_MANY); i++) words_read([&]() -> char *& { return in<char **>(self, WORDS)[i]; });
    read(in<void *>(self, NUMBERS), in(self, NUMBERS_MANY) * 4);
    for (int32_t i = 0; i < in<int32_t>(self, LARGE_MANY); i++) tell(0xcb6ac0, in<uint8_t *>(self, LARGE) + i * LARGE_SIZE, from);
    for (int32_t i = 0; i < in<int32_t>(self, SMALL_MANY); i++) tell(0xcb69e0, in<uint8_t *>(self, SMALL) + i * SMALL_SIZE, from);
    read(self + 0x9c, 4);
    read(self + 0xb0, 4);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x809020[] = {0x6a, 0xff, 0x68, 0xa3, 0xc9, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::TextWritten", 0x809020, first_0x809020, (&text_written), &g_repeats_zzzzy);
static const uint8_t first_0x7a13c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xbc, 0x59, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZY::GoesThere", 0x7a13c0, first_0x7a13c0, (&goes_there), &g_repeats_zzzzy);
static const uint8_t first_0x943360[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xb6, 0xac, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZY::PoolMade", 0x943360, first_0x943360, (&pool_made), &g_repeats_zzzzy);
static const uint8_t first_0x9455c0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x4f, 0xad, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZY::FloodBegun", 0x9455c0, first_0x9455c0, (&flood_begun), &g_repeats_zzzzy);
static const uint8_t first_0x4d0cb0[] = {0x51, 0x8b, 0x81, 0xa0, 0x00, 0x00, 0x00, 0x53, 0x55, 0x56, 0x8d, 0xb1, 0x94, 0x00};
REWRITE("RepeatsZZZZY::LightAdded", 0x4d0cb0, first_0x4d0cb0, (&light_added), &g_repeats_zzzzy);
static const uint8_t first_0x6b2880[] = {0x83, 0xec, 0x34, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x38, 0x56, 0x33, 0xf6, 0x3b, 0xc6};
REWRITE("RepeatsZZZZY::KeysHeard", 0x6b2880, first_0x6b2880, (&keys_heard), &g_repeats_zzzzy);
static const uint8_t first_0x77a620[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x83, 0xbf, 0xe4, 0x00, 0x00};
REWRITE("RepeatsZZZZY::GroupGathered", 0x77a620, first_0x77a620, (&group_gathered), &g_repeats_zzzzy);
static const uint8_t first_0xc733a0[] = {0x83, 0xec, 0x2c, 0x8b, 0xd1, 0x8b, 0x82, 0xa4, 0x06, 0x00, 0x00, 0x8b, 0x4c, 0x24};
REWRITE("RepeatsZZZZY::ListDrawn", 0xc733a0, first_0xc733a0, (&list_drawn), &g_repeats_zzzzy);
static const uint8_t first_0xc1ef70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0x75, 0x08};
REWRITE("RepeatsZZZZY::BoxSeen", 0xc1ef70, first_0xc1ef70, (&box_seen), &g_repeats_zzzzy);
static const uint8_t first_0x7ffdf0[] = {0x6a, 0xff, 0x68, 0xfc, 0xbb, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::ThingsRead", 0x7ffdf0, first_0x7ffdf0, (&things_read), &g_repeats_zzzzy);
static const uint8_t first_0x7096e0[] = {0x83, 0xec, 0x54, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x30, 0x84, 0xc0, 0x89, 0x7c};
REWRITE("RepeatsZZZZY::EdgesLookedAt", 0x7096e0, first_0x7096e0, (&edges_looked_at), &g_repeats_zzzzy);
static const uint8_t first_0x9ab5d0[] = {0x6a, 0xff, 0x68, 0xd2, 0x16, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::ListWindowEnded", 0x9ab5d0, first_0x9ab5d0, (&list_window_ended), &g_repeats_zzzzy);
static const uint8_t first_0xa1e230[] = {0x6a, 0xff, 0x68, 0xf1, 0xa8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::NameLookedAt", 0xa1e230, first_0xa1e230, (&name_looked_at), &g_repeats_zzzzy);
static const uint8_t first_0xc4e710[] = {0x6a, 0xff, 0x68, 0x03, 0x1d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::VerticesMade", 0xc4e710, first_0xc4e710, (&vertices_made), &g_repeats_zzzzy);
static const uint8_t first_0xa929f0[] = {0x83, 0xec, 0x24, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xed, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZY::DayDrawn", 0xa929f0, first_0xa929f0, (&day_drawn), &g_repeats_zzzzy);
static const uint8_t first_0x676e40[] = {0x6a, 0xff, 0x68, 0x62, 0x8d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::RidesWindowEnded", 0x676e40, first_0x676e40, (&rides_window_ended), &g_repeats_zzzzy);
static const uint8_t first_0x745e40[] = {0x6a, 0xff, 0x68, 0xe6, 0xe5, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::LookChosen", 0x745e40, first_0x745e40, (&look_chosen), &g_repeats_zzzzy);
static const uint8_t first_0x9d7200[] = {0x6a, 0xff, 0x68, 0xcb, 0x51, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::OwnNameFound", 0x9d7200, first_0x9d7200, (&own_name_found), &g_repeats_zzzzy);
static const uint8_t first_0x9124d0[] = {0x83, 0xec, 0x1c, 0x8b, 0x44, 0x24, 0x20, 0x8b, 0x54, 0x24, 0x28, 0x53, 0x55, 0x56};
REWRITE("RepeatsZZZZY::ModelSplit", 0x9124d0, first_0x9124d0, (&model_split), &g_repeats_zzzzy);
static const uint8_t first_0xbe6d40[] = {0x6a, 0xff, 0x68, 0xbb, 0xe3, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::DrawnOnMade", 0xbe6d40, first_0xbe6d40, (&drawn_on_made), &g_repeats_zzzzy);
static const uint8_t first_0x461650[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x23, 0xbb, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZY::WordsDrawn", 0x461650, first_0x461650, (&words_drawn), &g_repeats_zzzzy);
static const uint8_t first_0xbe5fd0[] = {0x6a, 0xff, 0x68, 0x86, 0xe3, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZY::FileOpened", 0xbe5fd0, first_0xbe5fd0, (&file_opened), &g_repeats_zzzzy);
static const uint8_t first_0xcb73d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc6, 0x5f, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZY::MeshRead", 0xcb73d0, first_0xcb73d0, (&mesh_read), &g_repeats_zzzzy);
