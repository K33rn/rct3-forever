// A way through water looked for, a shape at a time shown, windows ended and pointed at, shadows and outlines put together, land read and put back, room on the card.
#include "in_place_call.h"
#include "shadow_pieces.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzx;

Node *or_none(Node *one) { return one && one->next ? one : nullptr; }   // (the last of a list has none after it)
void put_after(Node *place, Node *one) {
    one->next = place->next;
    place->next->prev = one;
    one->prev = place;
    place->next = one;
}
Node *&list(void *of, uint32_t offset) { return in<Node *>(of, offset); }

// ---- 0xaab930 ----
// A way looked for from tile to tile: one that can be gone to next, unless it was come to for less. Those to go on from are in order by what they cost.
struct Reached {
    uint32_t table, tile[7];   // (the tile is kept as a reference)
    uint8_t side, half, unknown[2];
    int32_t from;
    float cost, left;
    int32_t steps;
    uint8_t is_over, unknown_too[3];
};
static_assert(sizeof(Reached) == 0x38 && __builtin_offsetof(Reached, from) == 0x24);
struct TilePlace { uint32_t table, tile[7], side_and_half; };
struct WayLooked {
    struct Open {
        int32_t more;
        Reached *all;
        int32_t room, many;
        int32_t *order, order_room, order_many;
    } *open;
    uint8_t *costs;
    int32_t now;
};
void __thiscall tile_reached(WayLooked *self, TilePlace place, uint32_t way, uint8_t is_apart, float cost) {
    g_repeats_zzzzzzzzzx++;
    enum : uint32_t { TILE = 0xac5bd0, PLACE_AS = 0x7cd120, REACHED = 0xaaa500, REFERS_AS = 0x7cbf50, ROOM = 0xaaabf0, ORDER_ROOM = 0x417c20, LOOKS = 0x13ce030, IS_TURNED = 0xc, COST_OF = 4, TABLE = 0xf70de0, IS_SHUT = 0x40 };
    enum : int32_t { NOT_YET = -1 };
    const auto let_go = [](uint32_t *its) {
        its[0] = TABLE;
        reference_gone(its, 4);
    };
    struct Seen { uint32_t look; int32_t which; } *const tile = of<Seen *>(TILE, &place);
    if (tile) {
        if (self->costs[IS_TURNED]) {   // (seen from the other side)
            uint32_t its = way & 0x3f;
            if ((int32_t)its < 8) its ^= 1;
            way = its | (way & 0x80) >> 1 | (way & 0x40) << 1;
        }
        const bool is_open = !(way & IS_SHUT);
        cost = kept(ask<Exact>(self->costs, COST_OF, way & 0x3f) * cost);
        if (is_apart) cost = kept((Exact)cost * at<float>(0xf720d4));
        if (is_open && cost > 0) {
            WayLooked::Open &open = *self->open;
            const int32_t before = tile->look == at(LOOKS) ? tile->which : NOT_YET;
            const Reached *const from = &open.all[self->now];
            if (before < 0 || (Exact)from->cost + cost + 0.5f < open.all[before].cost) {
                struct Given { WayLooked *self; TilePlace *place; const Reached *from; float cost; } given = {self, &place, from, cost};
                Reached made;
                const Reached *const its = (const Reached *)(uintptr_t)call_in_place(REACHED, &made, 0x34, [](uint8_t *room, void *context) {
                    const Given &given = *(const Given *)context;
                    tell(PLACE_AS, room + 4, given.place);
                    in<void *>(room, 0) = given.self->costs;
                    in<int32_t>(room, 0x28) = given.self->now;
                    in<const void *>(room, 0x2c) = given.from;
                    in<float>(room, 0x30) = given.cost;
                }, &given);
                if (before >= 0) open.all[before].is_over = 1;
                if (open.many >= open.room && open.many + open.more > open.room) tell(ROOM, &open.all, open.many + open.more);
                const int32_t which = open.many++;
                Reached &to = open.all[which];
                tell(REFERS_AS, to.tile, its->tile);
                to.side = its->side, to.half = its->half, to.from = its->from;
                in(&to.cost, 0) = in((void *)&its->cost, 0), in(&to.left, 0) = in((void *)&its->left, 0);
                to.steps = its->steps, to.is_over = its->is_over;

                int32_t place_of = open.order_many++;
                if (open.order_many > open.order_room) tell(ORDER_ROOM, &open.order, open.order_many);
                const auto costs = [&open](int32_t i) { return (Exact)open.all[i].left + open.all[i].cost; };
                while (place_of > 0) {
                    const int32_t above = (place_of - 1) >> 1, other = open.order[above];
                    if (!(costs(other) > costs(which))) break;
                    open.order[place_of] = other;
                    place_of = above;
                }
                open.order[place_of] = which;
                let_go(&made.table);
                tile->look = at(LOOKS), tile->which = which;
            }
        }
    }
    let_go(&place.table);
}

// ---- 0xc3ff60 ----
// A model shown as it is at a time, from what was read of it: of all it may be, the corners that are the same are drawn once, if that is worth it.
uint8_t __thiscall shown_at_its_time(uint8_t *self, uint32_t how, uint32_t unknown, uint32_t model, int32_t which) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { FROM = 0x28, MANY = 0x2c, IS_STILL = 0x30, STARTS = 0x34, LAST = 0x44, KIND = 0x60, IS_LATE = 0x65, LATE = 0x68, TIME = 0x80, BITS = 0x88, LOOKS_MANY = 0x90, LOOKS = 0x94, SAME = 0xb8 };
    enum : uint32_t { HAS_PARTS = 5, READ_TO = 0xc50b70, IS_READ = 0xc3e840, BEGUN = 0xc30290, PUT = 0xc3ad70, PUT_MORE = 0xc3d890, WORTH = 0xc302c0, FOUND_SAME = 0xc303c0, MOST_WORTH = 0xc30cc0, DRAWN = 0xc30ec0, ENDED = 0xc30c80, BITS_MANY = 0xc3b8e0, TRIANGLES = 0x13e69bc };
    enum : int32_t { ALL = -1 };
    const auto reads = [self](uint32_t time) { tell(READ_TO, in<void *>(in<void *>(self, FROM), 8), time); };
    uint32_t time = self[IS_STILL] && which != ALL ? 0 : in(self, TIME);
    if (in(self, KIND) == HAS_PARTS) {
        if (which < 0 || which >= in<int32_t>(self, MANY)) return 1;
        time += in<uint32_t *>(self, STARTS)[which];
    }
    if (self[IS_LATE] && tell<uint8_t>(IS_READ, self, which) && which == ALL) {
        reads(in(self, LATE));
        self[IS_LATE] = 0;
    }
    reads(self[IS_STILL] && which != ALL ? 0 : time);

    struct { uint32_t unknown[8]; } shape;
    tell(BEGUN, &shape, in(self, FROM), model, 1u);
    tell(PUT, self, &shape, which, time, model);
    tell(PUT_MORE, self, &shape, how, which, model);
    const auto worth = [&shape](void *same) { return tell<Exact>(WORTH, &shape, same); };
    const float plain = kept(worth(nullptr));
    void *const NO_USE = (void *)~0u;
    void **&all = in<void **>(self, SAME);   // (for each, and for the whole first)
    if (plain != 0) {
        if (!all) {
            const uint32_t bytes = in(self, MANY) * 4 + 4;
            void **const room = (void **)room_for_many(bytes);
            all = room;
            memset(room, 0, in(self, MANY) * 4 + 4);
        }
        void *const same = all[which + 1];
        if (!same) {
            void *const found = room_for_many(at(TRIANGLES) * 4);
            tell(FOUND_SAME, &shape, found);
            if (worth(found) < plain) all[which + 1] = found;
            else {
                all[which + 1] = NO_USE;
                freed(found);
            }
        } else if (same != NO_USE && plain < worth(same)) {
            freed(all[which + 1]);
            all[which + 1] = NO_USE;
        }
    }
    const bool is_drawn = of<Exact>(MOST_WORTH, &shape) > plain;
    if (is_drawn) {
        void *const same = all ? all[which + 1] : nullptr;
        tell(DRAWN, &shape, same == NO_USE ? nullptr : same);
    } else {   // (the card has no room for it)
        struct Look { void *its; uint32_t unknown; };
        for (int32_t i = 0; i < in<int32_t>(self, LOOKS_MANY); i++) {
            const auto its = [self, i] { return in<Look *>(self, LOOKS)[i].its; };
            ask(its(), 0x10);
            if (its()) ask(its(), 0x1c, 1u);
        }
        freed(in<void *>(self, LOOKS));
        in(self, LOOKS) = 0;
        tell(BITS_MANY, self + BITS, 0u);
        freed(nullptr);
    }
    at(TRIANGLES) = 0;
    in<int32_t>(self, LAST) = which;
    of(ENDED, &shape);
    return is_drawn;
}

// ---- 0x484880 ----
// What is under the pointer pressed on: its window asked for, or else it is told where it was pressed.
void __thiscall pressed_on(uint8_t *self, const float *pointer) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { PICKED = 0x1c, NOTE = 0x30, IS_NOTED = 0x58, NOTE_SHOWN = 0xc8 };
    enum : uint32_t { NOTE_ENDED = 0x6a65b0, RAY = 0xcd79c0, LOOKED_FOR = 0x44cc40, MET = 0x48c300, TRACKS = 0x13cead8, TRACK_MET = 0xb5f270, IS_UNDER_LAND = 0x8bc480, LAND_MET = 0x8c5360, TAKES_PRESSES = 0x12f0088, PRESSED = 0x10 };
    enum : uint32_t { HANDLE = 0xbc, MODEL_OF = 0x483ec0, SCREENS = 0x40, SCREENS_OF = 0x849d20, OWN_SCREEN = 0x483f00, RIDE_OF = 0x483fa0, SCREEN_OF_RIDE = 0x5d4940, OTHER_SCREEN = 0x483fd0, IS_BUSY = 0x48, OPENS = 0xb8, OPENS_OTHER = 0x28, STOPS = 0x1342708, IS_STOPPED = 0x41b160, SHOWN = 0x4842e0 };
    if (in(self, IS_NOTED)) {
        of(NOTE_ENDED, self + NOTE);
        hidden(in<void *>(self, NOTE_SHOWN));
    }
    reference(self, PICKED).let_go();
    void *const page = at<void *>(PAGE);
    const float across = kept(wide(page)), down = kept(high(page));
    const float right_of = kept(((Exact)pointer[0] + pointer[0]) - across);
    const Exact below_it = ((Exact)pointer[1] + pointer[1]) - down;
    struct Ray { float x, y, z; uint32_t none; } from, way, face;
    from.none = way.none = NO_NUMBER;
    tell(RAY, camera_now(), kept((Exact)right_of / across), kept(below_it / down), &from, &way);
    const uint32_t only[2] = {1, 0}, but[2] = {0, 0};
    float distance, away = 0;
    void *met = tell<void *>(MET, called<void *>(LOOKED_FOR), &from, &way, &distance, only, but);
    if (void *const track = tell<void *>(TRACK_MET, at<void *>(TRACKS), &from, &way, &away, -1))
        if (away < distance) met = track, distance = away;
    if (!met) return;
    if (!of<uint8_t>(IS_UNDER_LAND, grid_known())) {
        face.none = NO_NUMBER;
        float land_away;
        uint8_t column, row, side;
        if (tell<uint8_t>(LAND_MET, grid_known(), &from, &way, &land_away, &face, &column, &row, &side, 0u) && land_away < distance) return;
    }
    if (uint8_t *const thing = part_in(met, ATTRACTION))
        if (void *const its = in<void *>(in<void *>(thing, HANDLE), 0xc)) {
            uint8_t *const model = of<uint8_t *>(MODEL_OF, its);
            const auto screens = [model] { return of<void *>(SCREENS_OF, model + SCREENS); };
            if (model && screens()) {
                const auto free_one = [](uint8_t *screen) { return screen && !screen[IS_BUSY]; };
                uint8_t *screen = of<uint8_t *>(OWN_SCREEN, screens());
                if (!screen)
                    if (void *const ride = of<void *>(RIDE_OF, screens())) screen = of<uint8_t *>(SCREEN_OF_RIDE, ride);
                uint32_t opens = OPENS;
                if (!free_one(screen)) screen = of<uint8_t *>(OTHER_SCREEN, screens()), opens = OPENS_OTHER;
                if (free_one(screen)) {
                    if (ask<uint8_t>(screen, opens, model)) return;
                    if (void *const stops = at<void *>(STOPS))
                        if (of<uint8_t>(IS_STOPPED, stops)) return;
                    tell(SHOWN, self, screen);
                    return;
                }
            } else of(RIDE_OF, thing);   // (and nothing is done with it)
        }
    if (uint8_t *const takes = part_in(met, TAKES_PRESSES)) {
        const Place where = {kept((Exact)way.x * distance + from.x), kept((Exact)way.y * distance + from.y), kept((Exact)from.z + kept((Exact)way.z * distance))};
        ask(takes, PRESSED, &where);
    }
}

// ---- 0x6b0ea0 ----
// A window ended: no longer where it was, those in it let go of, and what was told of it.
struct WindowFlags { enum : uint32_t { IS_WAITED_FOR = 1, IS_TO_BE_PUT = 2, HAS_KEYS = 4, IS_SEEN = 0x20 }; };
enum WindowAt : uint32_t { ITS_LINK = 0x40, PARENT = 0x3c, HOW = 0x94, PLACED_X = 0x7c, PLACED_Y = 0x80 };
void keys_given_on(void *window, uint32_t how) {   // (to whichever had them before)
    enum : uint32_t { WITH_KEYS = 0x10ef244, GIVEN = 0x6b0740 };
    if (!(how & WindowFlags::HAS_KEYS)) return;
    const Node *const before = at<const Node *>(WITH_KEYS);
    of(GIVEN, before->prev && before ? before->value : nullptr);
}
enum : uint32_t { NO_KEYS = 0x6af2e0 };
void out_of_its_window(uint8_t *window) {
    enum : uint32_t { GOES_OUT = 0x18 };
    if (!in(window, PARENT)) return;
    ask(in<void *>(window, PARENT), GOES_OUT, window);
    unlink((Node *)(window + ITS_LINK));
    if (!in(window, PARENT)) return;
    if (in(window, HOW) & WindowFlags::HAS_KEYS) {
        of(NO_KEYS, window);
        keys_given_on(window, in(window, HOW));
    }
    in(window, PARENT) = 0;
}
void shared_by_fewer(uint32_t *&its) {   // (the last one ends it)
    --*its;
    uint32_t *const block = its;
    if (*block || !block) return;
    freed(in<void *>(block, 0xc));
    destroyed(block);
}
void __fastcall window_ended(uint8_t *self) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { LISTENS = 4, SHARED = 0x20, TOLD = 0x24, BEHIND = 0x4c, BEFORE = 0x64, SHARED_TOO = 0x98, TEXT = 0x9c, KEYS_LINK = 0xb8 };
    enum : uint32_t { TABLE = 0xf607d8, LISTENS_TABLE = 0xf607c0, TABLE_AT_LAST = 0xf2694c, POINTER = 0xdc, POINTER_X = 0xd4, POINTER_Y = 0xd8, PLACE_ON_PAGE = 0x6ad560, POINTED = 0x6af460, PUT = 0x6ae2f0, PICKED = 0x1305cec, CHILD_ENDED = 0x6b0e30, FREE = 0x10ef274, EACH_TOLD = 0x6ae7c0, ENDED_TO = 0xf606e0, TEXT_ENDED = 0xbd1880, LISTENS_ENDED = 0x6a1df0, OF_WINDOW = 0x18 };
    in(self, 0) = TABLE, in(self, LISTENS) = LISTENS_TABLE;
    uint32_t &how = in(self, HOW);
    if (how & WindowFlags::IS_WAITED_FOR) {
        of(NO_KEYS, self);
        keys_given_on(self, how);
        how &= ~WindowFlags::IS_WAITED_FOR;
        uint8_t *const parent = in<uint8_t *>(self, PARENT), *const page = at<uint8_t *>(PAGE);
        if (how & WindowFlags::IS_SEEN && parent && page) {   // (the pointer is over what was behind it)
            uint8_t *const pointer = in<uint8_t *>(page, POINTER);
            const float y = kept((Exact)in<float>(pointer, PLACED_Y) - in<float>(pointer, POINTER_Y)), x = kept((Exact)in<float>(pointer, PLACED_X) - in<float>(pointer, POINTER_X));
            float its[2];
            const float *const place = tell<const float *>(PLACE_ON_PAGE, parent, its);
            const Exact in_y = (Exact)y - place[1];
            const float in_x = kept((Exact)x - place[0]);
            uint8_t *const now = in<uint8_t *>(self, PARENT);
            ((void(__fastcall *)(void *, uint8_t, float, float))POINTED)(parent, 0, kept((Exact)in<float>(now, PLACED_X) + in_x), kept(in_y + in<float>(now, PLACED_Y)));
        }
        if (how & WindowFlags::IS_TO_BE_PUT) of(PUT, self);
    }
    Node *const keys = (Node *)(self + KEYS_LINK);
    if (keys->prev && keys->next && keys->next->prev == keys && keys->prev->next == keys) unlink(keys);
    if (at<void *>(PICKED) == self) at(PICKED) = 0;
    const auto given_back = [](Node *one, Node *free) {
        unlink(one);
        put_after(free, one);
    };
    while (Node *const one = or_none(list(self, BEHIND)))
        if (one->value) of(CHILD_ENDED, one->value);
        else given_back(one, at<Node *>(FREE));
    while (Node *const one = or_none(list(self, BEFORE)))
        if (one->value) out_of_its_window((uint8_t *)one->value);
        else given_back(one, at<Node *>(FREE));
    out_of_its_window(self);
    struct { uint32_t table; void *its; } ended = {ENDED_TO, self};
    tell(EACH_TOLD, self, &ended);

    struct Free { Node *first; Node *before_first; void *none; Node last; };   // (a list of its own, made when first needed)
    enum : uint32_t { NOT_TOLD = 0x1305d1c, IS_MADE = 0x1305d34 };
    static_assert(__builtin_offsetof(Free, last) == 0xc);
    Free &free = at<Free>(NOT_TOLD);
    if (!(at(IS_MADE) & 1)) {
        at(IS_MADE) |= 1;
        free = {&free.last, nullptr, nullptr, {nullptr, (Node *)&free, nullptr}};
    }
    while (Node *const one = or_none(list(self, TOLD))) {
        unlink(one);
        if (one->value) in(one->value, OF_WINDOW) = 0;
        else put_after(free.last.prev, one);
    }
    of(TEXT_ENDED, self + TEXT);
    shared_by_fewer(in<uint32_t *>(self, SHARED_TOO));
    shared_by_fewer(in<uint32_t *>(self, SHARED));
    of(LISTENS_ENDED, self + LISTENS);
    in(self, 0) = TABLE_AT_LAST;
}

// ---- 0x813910 ----
// A piece of a shadow put with those that it is nearest to, all on one sheet: with one that it is over, or that it fills well enough, or by itself.
struct Shadows {
    uint32_t about[2];
    Shadow **all;
    int32_t *order, many, room;
};
void blank(Shadow *its) {   // (nothing in it yet: its sides are as far off as can be)
    enum : uint32_t { FAR_OFF = 0x501502f9, FAR_BACK = 0xd01502f9 };
    uint32_t *const all = (uint32_t *)its;
    for (uint32_t i = 2; i < 10; i++) all[i] = i & 2 ? FAR_OFF : FAR_BACK;
    all[10] = all[11] = 0;
    its->is_new = its->is_to_be_drawn = 0;
    its->about[0] = its->about[1] = 0, its->about[2] = ONE;
    for (uint32_t i = 16; i < 20; i++) all[i] = 0;
}
void __thiscall shadow_piece_put(Shadows *self, int32_t square, int32_t side, const Rect *where) {
    g_repeats_zzzzzzzzzx++;
    enum : uint32_t { RECT_AS = 0xbe7450, MADE = 0x80e260, PIECE_ADDED = 0x811be0, PLACE_OF = 0x80e1a0, ORDER_OF = 0x80e200, WITH = 0x80fcc0, PUT_BACK = 0x813280, JOINED = 0x8133c0 };
    enum : int32_t { AT_FIRST = 8, NOT_ANY = -1 };
    struct With { uint8_t is_known, unknown[3]; uint32_t whole, both; float share; };
    With *&with = at<With *>(0x130ac90);
    int32_t &with_room = at<int32_t>(0x130ac94);
    const ShadowSquare &its_square = ShadowSquare::all()[square];
    ShadowPiece piece;
    piece.square = square, piece.side = side;
    tell(RECT_AS, &piece, where);
    piece.height = its_square.height;
    const auto added_alone = [&](Shadow *to) {
        its_square.sides[side].its = to;
        const Exact all = ((Exact)piece.back - piece.front) * ((Exact)piece.right - piece.left);
        const float size = kept(all);
        tell(PIECE_ADDED, to, &piece, size, size, kept(all / size));
    };
    if (self->many <= 0) {
        self->many = 1, self->room = AT_FIRST;
        self->all = (Shadow **)room_for_many(AT_FIRST * 4);
        void *const room = memory(sizeof(Shadow));
        self->all[0] = room ? of<Shadow *>(MADE, room) : nullptr;
        for (uint32_t i = 0; i < 2; i++) self->all[0]->unknown[i] = self->about[i];
        self->order = (int32_t *)room_for_many(self->room * 4);
        self->order[0] = 0;
        added_alone(self->all[0]);
        return;
    }
    if (with_room < self->many) {
        const int32_t many = self->many;
        if (with) {
            freed(with);
            with = nullptr;
        }
        if (many) with = (With *)room_for_many(many * sizeof(With));
        with_room = many;
    }
    for (int32_t i = 0; i < self->many; i++) with[i].is_known = 0;
    const int32_t at_place = tell<int32_t>(PLACE_OF, self, where->left), in_order = tell<int32_t>(ORDER_OF, self, where->right);
    int32_t best = NOT_ANY;
    float most = 0;
    bool is_over = false;
    for (int32_t i = 0; i < self->many && !is_over; i++) {
        Shadow *const its = self->all[i];
        With &both = with[i];
        both.is_known = 1;
        tell(WITH, its, &piece, &both.whole, &both.both, &both.share);
        is_over = its->right > where->left && its->left < where->right && its->back > where->top && its->front < where->bottom;
        if (is_over) best = i;
        else if (both.share > most) in(&most, 0) = in(&both.share, 0), best = i;
    }
    if (is_over || most > 0.5f) {
        its_square.sides[side].its = self->all[best];
        tell(PIECE_ADDED, self->all[best], &piece, with[best].whole, with[best].both, with[best].share);
    } else {
        Shadow *const made = (Shadow *)memory(sizeof(Shadow));
        if (made) blank(made);
        for (uint32_t i = 0; i < 2; i++) made->unknown[i] = self->about[i];
        const auto later = [at_place](int32_t which) { return which >= at_place ? which + 1 : which; };
        if (self->many >= self->room) {   // (how much room there is now is not written down: it is made anew each time from then on)
            Shadow **const old = self->all;
            int32_t *const old_order = self->order;
            const uint32_t bytes = self->many * 2 * 4;
            self->all = (Shadow **)room_for_many(bytes);
            self->order = (int32_t *)room_for_many(bytes);
            for (int32_t i = 0; i < at_place; i++) self->all[i] = old[i];
            self->all[at_place] = made;
            for (int32_t i = self->many; i > at_place; i--) self->all[i] = old[i - 1];
            for (int32_t i = 0; i < in_order; i++) self->order[i] = later(old_order[i]);
            self->order[in_order] = at_place;
            for (int32_t i = self->many; i > in_order; i--) self->order[i] = later(old_order[i - 1]);
            freed(old);
            freed(old_order);
        } else {
            for (int32_t i = self->many; i > at_place; i--) self->all[i] = self->all[i - 1];
            self->all[at_place] = made;
            for (int32_t i = self->many; i > in_order; i--) self->order[i] = later(self->order[i - 1]);
            self->order[in_order] = at_place;
            for (int32_t i = 0; i < in_order; i++) self->order[i] = later(self->order[i]);
        }
        self->many++;
        added_alone(made);
        best = at_place;
    }
    if (best == NOT_ANY) return;
    int32_t place = 0;
    while (place < self->many && self->order[place] != best) place++;
    tell(JOINED, self, place < self->many ? tell<int32_t>(PUT_BACK, self, best, place) : best);
}

// ---- 0x8d68e0 ----
// The land as it was kept in an older file, read: each square's corners, the grounds on it if they are still known, and how it is.
struct ReadFrom {   // (a part of it at a time)
    uint32_t unknown;
    int32_t at, first, end;
    uint32_t more;
    uint8_t held[1];
    void read(void *to, int32_t size) {
        if (at >= first && at + size <= end) {
            memcpy(to, held + (at - first), size);
            at += size;
        } else tell(0x809210, this, to, size);
    }
    template <class T> T next() {
        T its;
        read(&its, sizeof its);
        return its;
    }
};
void __thiscall old_land_read(uint8_t *self, uint32_t place, ReadFrom *from, uint32_t) {
    g_repeats_zzzzzzzzzx++;
    enum : uint32_t { LANDS = 0x28, LAND_MADE = 0x8c8ba0, IS_PLAIN = 0x10edc58, GROUNDS = 0x1339fb4, IS_THERE = 0xbd1420, CHANGED = 0xc, ALL_CHANGED = 0x3f, HEAD = 0x12, LATER_HEAD = 0x1a };
    struct Square { uint32_t corners[4]; uint8_t ground, edge, how, unknown[5]; };
    struct Read { uint32_t corners[4]; uint8_t ground, edge, unknown, sides; uint8_t how, unknown_too[3]; } read;
    static_assert(sizeof(Square) == 0x18 && sizeof(Read) == 0x18);
    enum : uint32_t { WITHOUT_HOW = 0x14 };
    const auto next = [from](auto &to) { from->read(&to, sizeof to); };
    uint32_t size, start[2], each[2];
    uint8_t across, along;
    next(size), next(across), next(along);
    const uint32_t many = along * across;
    const auto is_of = [&](uint32_t square) { return size == many * square + HEAD || size == many * square + LATER_HEAD; };
    const bool is_oldest = is_of(WITHOUT_HOW), is_known = is_oldest || is_of(sizeof(Read));
    next(start[0]), next(start[1]), next(each[0]), next(each[1]);
    uint8_t *&land = *(uint8_t **)(in<uint8_t *>(in<void *>(self, 4), LANDS) + place);
    land = ((uint8_t * (__fastcall *)(uint8_t, uint8_t, const void *, const void *, uint8_t))LAND_MADE)(across, along, start, each, !at(IS_PLAIN));
    uint8_t *const grounds = at<uint8_t *>(GROUNDS);
    const auto if_there = [grounds](uint8_t which, uint32_t all, uint32_t last) -> uint8_t {
        enum : uint32_t { EACH = 0x1c };
        if (which > in<int32_t>(grounds, last)) return 0;
        return tell<uint8_t>(IS_THERE, in<uint8_t *>(grounds, all) + which * EACH, 0u) ? which : 0;
    };
    if (is_known)
        for (uint8_t row = 0; row < along; row++)
            for (uint8_t column = 0; column < across; column++) {
                from->read(&read, is_oldest ? (uint32_t)WITHOUT_HOW : (uint32_t)sizeof read);
                const auto square = [&]() -> Square & { return in<Square *>(land, 0x24)[land[ACROSS] * row + column]; };
                for (uint32_t i = 0; i < 4; i++) square().corners[i] = read.corners[i];
                const uint8_t ground = if_there(read.ground, 0x38, 0x40);
                square().ground = ground;
                const uint8_t edge = if_there(read.edge, 0x44, 0x4c);
                square().edge = edge;
                const uint32_t sides = is_oldest ? 4 : 8;
                for (uint32_t i = 0; i < sides; i++) {
                    const bool is_set = is_oldest ? i & read.sides : read.how >> i & 1;   // (of the oldest it is not each side's own that is asked)
                    square().how = is_set ? square().how | 1 << i : square().how & ~(1 << i);
                }
            }
    ask(land, CHANGED, 0u, 0u, (uint32_t)(uint8_t)(across - 1), (uint32_t)(uint8_t)(along - 1), (uint32_t)ALL_CHANGED);
}

// ---- 0x8f9db0 ----
// What was done to the land paid for, and kept as it is now; or put back as it was when it cannot be.
struct LandSquare {
    struct Own { float corners[4]; Node link; };
    float corners[4];
    uint32_t unknown;
    Own *own;
};
static_assert(sizeof(LandSquare) == 0x18);
void __thiscall land_paid_for(uint8_t *self, uint32_t) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { LEFT_IS = 0x38, TOP_IS, RIGHT_IS, BOTTOM_IS, WERE = 0x3c, COSTS = 0x68 };
    enum : uint32_t { COSTS_SAID = 0x6c2e80, AMOUNT = 0x104, PAID = 0x6bce00, FOR_LAND = 3, FREE = 0x10f0ab4, LAND_TOLD = 0x8fb270, WIDER = 0x8bcff0, CHANGED = 0xc, HOW_CHANGED = 7 };
    uint8_t *const grid = grid_known();
    const auto each = [self, grid](auto f) {
        for (uint32_t row = self[TOP_IS]; row <= self[BOTTOM_IS]; row++)
            for (uint32_t column = self[LEFT_IS]; column <= self[RIGHT_IS]; column++) f(in<LandSquare *>(grid, 0x24)[grid[ACROSS] * row + column]);
    };
    Exact moved = 0;
    const float *was = in<const float *>(self, WERE);
    each([&](const LandSquare &its) {
        for (const float corner : its.corners) moved = __builtin_fabsl((Exact)*was++ - corner) + moved;
    });
    tell(COSTS_SAID, in<void *>(self, COSTS), whole(moved * at<float>(0xf29688)));
    const uint32_t amount = in(in<void *>(self, COSTS), AMOUNT);
    const bool is_paid = tell<uint8_t>(PAID, the_park(), amount, (uint32_t)FOR_LAND, 0u, 0u);
    each([is_paid](LandSquare &its) {
        LandSquare::Own *const own = its.own;
        if (!own) return;
        if (!is_paid) memcpy(its.corners, own->corners, sizeof its.corners);
        put_after(at<Node *>(FREE), &own->link);
        its.own = nullptr;
    });
    ((void(__fastcall *)(uint8_t, uint8_t, uint32_t, uint32_t))LAND_TOLD)(self[LEFT_IS], self[TOP_IS], self[RIGHT_IS], self[BOTTOM_IS]);
    uint8_t left = self[LEFT_IS], top = self[TOP_IS], right = self[RIGHT_IS], bottom = self[BOTTOM_IS];
    tell(WIDER, grid, &left, &top, &right, &bottom);
    ask(grid, CHANGED, (uint32_t)left, (uint32_t)top, (uint32_t)right, (uint32_t)bottom, (uint32_t)HOW_CHANGED);
}

// ---- 0x85f4f0 ----
// Whether two things on the squares are in each other's way there: by their shapes, where those are known.
struct Built {
    const struct BuiltPlan *plan;
    int32_t column, row, height, turned, rest[2];
};
struct BuiltPlan {
    struct Square { uint32_t unknown; int32_t bottom, top; uint32_t unknown_too[2]; };
    uint32_t unknown, flags, unknown_two[2];
    int32_t across, along;
    const Square *squares;
    enum : uint32_t { HAS_NO_SHAPE = 0x100000 };
};
static_assert(sizeof(Built) == 0x1c && sizeof(BuiltPlan::Square) == 0x14 && __builtin_offsetof(BuiltPlan, squares) == 0x18);
uint8_t __fastcall in_the_way(const Built *one, void *thing, const Built *other, void *other_thing, int32_t x, int32_t z, uint8_t only_first) {
    g_repeats_zzzzzzzzzx++;
    enum : uint32_t { MODEL = 0x9c, LOOKS = 0x94, SHAPES = 0x5bd2f0, SHAPE_OF = 0xcdeb10, IS_KNOWN = 8, SQUARE_IN = 0x827530, PLACED = 0x85cc50, MEETS = 0xcdc480, PLAINLY = 0x85eee0 };
    const auto shape_of = [](const Built &built, void *thing) -> uint8_t * {
        if (built.plan->flags & BuiltPlan::HAS_NO_SHAPE) return nullptr;
        const uint32_t model = ask(thing, MODEL), looks = ask(thing, LOOKS);
        if (!model || !looks) return nullptr;
        uint8_t *const its = tell<uint8_t *>(SHAPE_OF, called<void *>(SHAPES), model, looks);
        return its && its[IS_KNOWN] ? its : nullptr;
    };
    const auto plainly = (uint8_t(__fastcall *)(const Built *, const Built *, int32_t, int32_t))PLAINLY;
    uint8_t *const shape = shape_of(*one, thing), *const other_shape = shape_of(*other, other_thing);
    if (!shape && !other_shape) return plainly(one, other, x, z);
    if (!shape || !other_shape) {   // (the one with a shape first)
        const Built with = shape ? *one : *other, without = shape ? *other : *one;
        return plainly(&with, &without, x, z);
    }
    struct In { int32_t column, row; } in_one, in_other;
    tell(SQUARE_IN, (void *)one, x, z, &in_one.column, &in_one.row);
    tell(SQUARE_IN, (void *)other, x, z, &in_other.column, &in_other.row);
    const auto square = [](const Built &built, const In &at) -> const BuiltPlan::Square & { return built.plan->squares[built.plan->across * at.row + at.column]; };
    const BuiltPlan::Square &its = square(*one, in_one), &others = square(*other, in_other);
    if (its.bottom + one->height >= others.top + other->height || its.top + one->height <= others.bottom + other->height) return 0;
    struct alignas(16) Pose { float all[16]; } pose, other_pose;
    const auto placed = [](Pose &to, const Built &built) { ((void(__fastcall *)(Pose *, const BuiltPlan *, int32_t, int32_t, int32_t, int32_t, int32_t))PLACED)(&to, built.plan, built.column, built.row, built.height, built.turned, built.rest[0]); };
    placed(pose, *one);
    placed(other_pose, *other);
    enum Parts : uint32_t { HARD = 0, SOFT = 2 };
    static constexpr Parts WAYS[][2] = {{SOFT, SOFT}, {HARD, HARD}, {SOFT, HARD}, {HARD, SOFT}};
    for (const auto &way : WAYS) {
        if (tell<uint8_t>(MEETS, shape, &pose, (uint32_t)way[0], in_one.column, in_one.row, other_shape, &other_pose, (uint32_t)way[1], in_other.column, in_other.row)) return 1;
        if (only_first) return 0;
    }
    return 0;
}

// ---- 0x736d50 ----
// The pieces of a way put in order from where it begins, each after the one that leads to it: those that none leads to are not of it any more.
void __fastcall way_followed(uint8_t *self) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { WAITING = 0x44, IN_ORDER = 0x54, MANY = 0x5c, LAST = 0x64, ITS_RIDE = 0x90, STATION = 0xa4 };
    enum : uint32_t { RIDE_WITH_WAYS = 0x12f51b4, PIECE_OFF = 0x72d2d0, STATION_OF = 0x5316a0, BEGINS = 0x5362b0, FREE = 0x10ef72c, LEADS_TO = 0x7291e0, HEIGHT_AFTER = 0x728d70, PATHS = 0x40a010, ARE_CHANGED = 0x91 };
    enum PieceAt : uint32_t { X = 0x88, Z = 0x89, TURNS = 0xd0, ITS_WAY = 0xd4 };
    uint8_t *const ride = (uint8_t *)find_interface(in<uint8_t *>(self, ITS_RIDE + 4), (const int32_t *)RIDE_WITH_WAYS);
    if (ride) made_known(ride);
    if (!ride || !tell(STATION_OF, ride, in(self, STATION))) {
        while (Node *const one = or_none(list(self, WAITING))) of(PIECE_OFF, one->value);
        ask(self, 0, 1u);
        return;
    }
    uint8_t x, z, way;
    int32_t height;
    tell(BEGINS, ride, in(self, STATION), &x, &z, &way, &height);
    const auto leads = [&](const Node *one) {
        uint8_t *const piece = (uint8_t *)one->value;
        return piece[X] == x && piece[Z] == z && tell<uint8_t>(LEADS_TO, piece, (uint32_t)way, height);
    };
    Node **const all = (Node **)room_for_many(in(self, MANY) * 4);
    Node *next = nullptr;
    uint32_t taken = 0;
    for (Node *one = or_none(list(self, WAITING)); one;) {
        Node *const after = or_none(one->next);
        all[taken++] = one;
        if (!next && leads(one)) next = one;
        unlink(one);
        put_after(at<Node *>(FREE), one);
        one = after;
    }
    int32_t left = in<int32_t>(self, MANY);
    while (left && next) {
        unlink(next);
        put_after(list(self, IN_ORDER), next);
        uint8_t *const piece = (uint8_t *)next->value;
        refers_to(self + LAST, piece);
        for (int32_t i = 0; i < left; i++)
            if (all[i] == next) {
                all[i] = all[left - 1];
                break;
            }
        left--;
        static constexpr struct { int8_t x, z; uint8_t way; } WAYS[] = {{-1, 0, 1}, {1, 0, 0}, {0, -1, 3}, {0, 1, 2}};
        const uint8_t turns = piece[TURNS];
        if (turns < 4) x += WAYS[turns].x, z += WAYS[turns].z, way = WAYS[turns].way;
        height = tell<int32_t>(HEIGHT_AFTER, piece, (uint32_t)turns);
        next = nullptr;
        for (int32_t i = 0; i < left && !next; i++)
            if (leads(all[i])) next = all[i];
    }
    if (left) {
        int32_t &many = in<int32_t>(self, MANY);
        if (left == many) ask(self, 0, 1u);
        else many -= left;
        for (int32_t i = 0; i < left; i++) reference(all[i]->value, ITS_WAY).let_go();
    }
    freed(all);
    if (left) called<uint8_t *>(PATHS)[ARE_CHANGED] = 1;
}

// ---- 0x419510 ----
// Lines that go round squares joined at their ends, each until it is closed; then lines begun anew from the edges that are left.
struct Outline {
    Node link;
    int32_t many;
    const int32_t *points;
    uint32_t unknown[7];
    void *at_first, *at_last, *unknown_too[4];
    int32_t first() const { return points[0]; }
    int32_t last() const { return points[many - 1]; }
};
static_assert(sizeof(Outline) == 0x48 && __builtin_offsetof(Outline, at_first) == 0x30);
void __thiscall outlines_joined(uint8_t *self, uint8_t *from) {
    g_repeats_zzzzzzzzzx++;
    enum : uint32_t { EDGES = 4, WAITING = 0x10, DONE = 0x48, TABLE_MADE = 0xbe79b0, NUMBER_OF = 0x416ea0, TABLE_ENDED = 0xbe88b0, PUT_IN = 0xbe8230, FOUND_IN = 0xbe82b0, FIRST_IN = 0xbe8400, NOT_IN = 0x418f00 };
    enum : uint32_t { LINE_MADE = 0x417d70, FOLLOWED = 0x419070, JOINED = 0x4180e0, LINE_ENDED = 0x4188f0 };
    struct { uint32_t all[3]; } ends;   // (of those that wait, by where they end)
    tell(TABLE_MADE, &ends, (uint32_t)NUMBER_OF, 0u);
    void *const edges = from + EDGES;
    const auto line_from = [&](int32_t point) {   // (along the edges, which are then gone)
        Outline *const line = (Outline *)made_new(sizeof(Outline), LINE_MADE, in(from, 0));
        tell(FOLLOWED, self, line, from, point);
        return line;
    };
    const auto joined = [](Outline *to, Outline *line) {
        tell(JOINED, to, line);
        if (!line) return;
        of(LINE_ENDED, line);
        destroyed(line);
    };
    const auto waits_at = [&ends](int32_t point) { return tell<Outline *>(FOUND_IN, &ends, point); };
    const auto taken = [&ends](Outline *line) { tell(NOT_IN, &ends, line); };
    for (const Node *one = or_none(list(from, WAITING)); one; one = or_none(one->next)) {
        Outline *const line = (Outline *)one->value;
        line->at_first = tell<void *>(PUT_IN, &ends, line->first(), line);
        line->at_last = tell<void *>(PUT_IN, &ends, line->last(), line);
    }
    while (Node *const one = or_none(list(from, WAITING))) {
        unlink(one);
        Outline *const line = (Outline *)one->value;
        taken(line);
        for (bool is_longer = true; is_longer;) {
            is_longer = false;
            const auto by_edges = [&](int32_t point) {
                if (!tell(FOUND_IN, edges, point)) return;
                joined(line, line_from(point));
                is_longer = true;
            };
            const auto by_other = [&](int32_t point) {
                Outline *const other = waits_at(point);
                if (!other) return;
                unlink(&other->link);
                taken(other);
                joined(line, other);
                is_longer = true;
            };
            by_edges(line->last());
            by_edges(line->first());
            by_other(line->last());
            by_other(line->first());
        }
        put_after(list(self, DONE), &line->link);
    }
    while (const int32_t *const edge = of<const int32_t *>(FIRST_IN, edges)) {
        const int32_t point = *edge;
        Outline *const line = line_from(point);
        put_after(list(self, DONE), &line->link);
        joined(line, line_from(point));   // (the other way from there)
    }
    of(TABLE_ENDED, &ends);
}

// ---- 0xbc34f0 ----
// A model read from its file a part at a time: what it is and how large, then its coarse shapes, the names of its bones, and those of its looks.
struct ModelNames {
    uint32_t bones_many, looks_many, kinds_many, unknown_many;
    void *bones, *bone_room;
    const uint16_t (*kind_has)[2];
    uint16_t *bones_named, *looks_named, *kinds_named, *more_named;
};
static_assert(sizeof(ModelNames) == 0x2c);
struct Model {
    uint8_t unknown[2];
    uint16_t is;
    uint8_t sizes_many, sizes_kept;
    uint16_t parts_many;
    uint32_t unknown8[10];
    uint32_t *parts;
    ModelNames *names;
    uint8_t *sizes;
    struct Weights { uint32_t unknown; uint16_t many, unknown6; uint32_t unknown8; void *all; uint32_t unknown10; } **weights;
    void *coarse, *room, *names_room;
    uint32_t extra;
    enum : uint16_t { HAS_COARSE = 1, HAS_SHAPES = 4, HAS_BONES = 8, HAS_LOOKS = 0x10 };
};
static_assert(__builtin_offsetof(Model, parts) == 0x30 && __builtin_offsetof(Model, extra) == 0x4c && sizeof(Model::Weights) == 0x14);
uint32_t name_number(const char *name) {   // whatever the case of its letters
    uint32_t number = 0x1505;
    for (; *name; name++) {
        const uint32_t letter = (uint32_t)(int32_t)*name;
        number = number * 33 + (letter >= 'A' && letter <= 'Z' ? letter + 0x20 : letter);
    }
    return number;
}
void __thiscall model_read_on(Model *self, void *file, uint32_t size) {
    g_repeats_zzzzzzzzzx++;
    enum : uint32_t { HERE = 0xbe40b0, GO_TO = 0xbe4090, READ = 0xbe5020, ROOMS = 0xbce1d0, ROOM = 0, ROOM_FOR = 8, FOR_MODELS = 0x40, SHAPES_PUT = 0xbc2ef0, TEXT_ROOM = 0xbce020, TEXT_ENDED = 0xbce060, SOURCE = 0xfa0074, NAMES = 0x13e6998, NAMED = 0xc2fb10 };
    enum Most : uint32_t { MOST_PARTS = 0x13d0a44, MOST_BONES = 0x13d0a48, MOST_WEIGHTS = 0x13d0a4c };
    const auto at_least = [](uint32_t most, uint32_t its) { if (at(most) < its) at(most) = its; };
    const auto read = [file](void *to, uint32_t bytes) { tell(READ, file, to, bytes); };
    const auto to_sixteen = [](uint8_t *place) { return (uint8_t *)(((uintptr_t)place + 15) & ~(uintptr_t)15); };
    const auto text_room = [](uint32_t bytes, uint32_t line) { return ((char *(__fastcall *)(uint32_t, uint32_t, uint32_t))TEXT_ROOM)(bytes, SOURCE, line); };
    if (!self->room) {
        of(HERE, file);
        const uint32_t sizes_many = self->sizes_many, plain_many = sizes_many - self->sizes_kept;
        self->room = ask<void *>(called<void *>(ROOMS), ROOM_FOR, (uint32_t)FOR_MODELS, size);
        read(self->room, size);
        const uint32_t *const many = (const uint32_t *)self->room;
        uint8_t *place = (uint8_t *)(many + 4);
        const uint32_t bones = many[0], looks = many[1], kinds = many[2], more = many[3], bytes = (bones + looks + kinds + more) * 2;
        uint16_t *const numbers = ask<uint16_t *>(called<void *>(ROOMS), ROOM, bytes);
        self->names_room = numbers;
        memset(numbers, 0, bytes);
        if (const uint32_t extra = self->extra) {
            self->extra = (uint32_t)(uintptr_t)place;
            place += extra * 4;
        }
        enum : uint32_t { BONE = 0x60 };
        ModelNames *const names = self->names = (ModelNames *)memory(sizeof(ModelNames));
        names->bones_many = bones, names->looks_many = looks, names->kinds_many = kinds, names->unknown_many = more;
        names->bones_named = numbers, names->looks_named = names->bones_named + bones, names->kinds_named = names->looks_named + looks * 2,   // (twice as far on as they need)
        names->more_named = names->kinds_named + kinds;
        names->bones = place = to_sixteen(place);
        names->bone_room = place += bones * BONE;
        names->kind_has = (const uint16_t(*)[2])(place += bones * 4);
        at_least(MOST_BONES, bones);
        self->parts = (uint32_t *)(place = to_sixteen(place + kinds * 4));
        at_least(MOST_PARTS, self->parts_many);
        place += self->parts_many * 4;
        for (uint32_t i = 0; i < self->parts_many; i++) {   // (how long each is, until then)
            const uint32_t long_it_is = self->parts[i];
            self->parts[i] = (uint32_t)(uintptr_t)place;
            place += long_it_is;
        }
        enum : uint32_t { SIZE = 0x14 };
        self->sizes = place = to_sixteen(place);
        self->weights = (Model::Weights **)(place += sizes_many * SIZE);
        place += sizes_many * 4;
        for (uint32_t i = 0; i < self->sizes_many; i++)
            if (self->weights[i]) {
                self->weights[i] = (Model::Weights *)place;
                place += sizeof(Model::Weights);
            }
        tell(SHAPES_PUT, self, to_sixteen(place), plain_many, sizes_many);
        return;
    }
    const auto named = [names_known = at<void *>(NAMES)](const char *&text, uint16_t *to, uint32_t many) {
        for (uint32_t i = 0; i < many; i++) {
            to[i] = tell<uint16_t>(NAMED, names_known, text, name_number(text));
            text += strlen(text) + 1;
        }
    };
    ModelNames *const names = self->names;
    if (!(self->is & (Model::HAS_COARSE | Model::HAS_SHAPES))) {
        const uint32_t plain_many = self->sizes_many - self->sizes_kept;
        self->coarse = room_for_many(size);
        read(self->coarse, size);
        tell(SHAPES_PUT, self, self->coarse, 0u, plain_many);
        *(uint8_t *)&self->is |= Model::HAS_SHAPES;
    } else if (names->bones_many && !(self->is & Model::HAS_BONES)) {
        enum : uint32_t { LINE = 0x10b };
        char *const room = text_room(size, LINE);
        read(room, size);
        const char *text = room;
        named(text, names->bones_named, names->bones_many);
        *(uint8_t *)&self->is |= Model::HAS_BONES;
        of(TEXT_ENDED, room);
    } else if ((names->looks_many || names->kinds_many) && !(self->is & Model::HAS_LOOKS)) {
        enum : uint32_t { LINE = 0x128 };
        uint32_t length;
        read(&length, 4);
        char *const room = text_room(length, LINE);
        read(room, length);
        const char *text = room;
        named(text, names->looks_named, names->looks_many);
        named(text, names->kinds_named, names->kinds_many);
        int32_t more = 0;
        for (uint32_t i = 0; i < names->kinds_many; i++) more += names->kind_has[i][0];
        named(text, names->more_named, more > 0 ? more : 0);
        for (uint32_t i = 0; i < self->sizes_many; i++)
            if (Model::Weights *const its = self->weights[i]) {
                of(HERE, file);
                at_least(MOST_WEIGHTS, its->many);
                its->all = room_for_many(its->many * 16);
                read(its->all, its->many * 16);
                of(HERE, file);
            }
        of(TEXT_ENDED, room);
    } else {   // (there should be no more of it)
        __builtin_debugtrap();
        tell(GO_TO, file, of(HERE, file) + size);
    }
}

// ---- 0x844c40 ----
// The cars of a train, each made by its kind, those of the ride as well, in a list of them all.
uint8_t *__thiscall cars_made(uint8_t *self, Node **kinds, uint32_t how, uint32_t about, uint8_t *train, uint32_t whole_or_on) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { FIRST_NODE = 0xc, LAST_NODE = 0x18, NUMBERS = 0x24, FIRST = 0x34, LAST = 0x38, RIDE_FIRST = 0x3c, RIDE_LAST = 0x40, END = 0x44 };
    enum : uint32_t { BEGUN = 0x845e90, TABLE = 0xf77b10, CAR_MADE = 0x84c160, CAR_SIZE = 0xf0, THING_MADE = 0x84cff0, THING_SIZE = 0x130, CAR_IN_THING = 0x40, PUT = 0x846af0, OTHER_MADE = 0x5cf7b0, RIDE_KINDS = 0x5d1080, NUMBERS_MANY = 0x8446d0, MODEL = 0x6f4, ITS_RIDE = 0x360, RIDE_PART = 0x12f54e0 };
    of(BEGUN, self);
    in(self, 0) = TABLE;
    memset(self + FIRST_NODE, 0, END - FIRST_NODE);
    list(self, FIRST_NODE) = (Node *)(self + LAST_NODE);
    list(self, LAST_NODE + 4) = (Node *)(self + FIRST_NODE);
    const auto added = [self](void *car) {
        Node *const one = (Node *)memory(sizeof(Node));
        if (one) one->value = car;
        put_after(list(self, LAST_NODE + 4), one);
    };
    int32_t many = 0;
    const auto made = [&](uint8_t *kind, bool is_thing, uint32_t on, uint32_t first, uint32_t last) {
        uint8_t *car = (uint8_t *)made_new(CAR_SIZE, CAR_MADE, kind, how, about);
        if (is_thing) {
            uint8_t *const thing = (uint8_t *)made_new(THING_SIZE, THING_MADE, car, 0u, 0u, 0u);
            made_known(thing);
            deleted(car);
            car = thing + CAR_IN_THING;
        }
        tell(PUT, car, train ? in(train, MODEL) : 0u, on, (uint32_t)kind[0x30]);
        if (!in(self, first)) in<void *>(self, first) = car;
        in<void *>(self, last) = car;
        added(car);
        many++;
    };
    const auto other_made = [&](void *kind, const uint8_t *on) {   // (some go with another)
        enum : uint32_t { KIND = 0x10, HAS_OTHER = 3, FLAGS = 0x18, IS_WITH = 0x40 };
        if (in((void *)on, KIND) != HAS_OTHER && !(on[FLAGS] & IS_WITH)) return;
        uint8_t *const its = ((uint8_t * (__fastcall *)(void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))OTHER_MADE)(train, kind, 0, 0, 0, 0, 0, 0, 0);
        if (!its) return;
        added(its + CAR_IN_THING);
        many++;
    };
    const auto all_made = [&](Node *of_kinds, bool is_thing, uint32_t first, uint32_t last) {
        for (Node *one = or_none(of_kinds); one; one = or_none(one->next)) {
            uint8_t *const kind = (uint8_t *)one->value, *const on = in<uint8_t *>(kind, 8);
            made(kind, is_thing, (uint32_t)(uintptr_t)on, first, last);
            other_made(kind, on);
        }
    };
    all_made(*kinds, (uint8_t)whole_or_on, FIRST, LAST);
    const int32_t own_many = many;   // (the ride's are not counted)
    uint8_t *const ride = (uint8_t *)ref_interface<RIDE_PART>(train + ITS_RIDE);
    if (Node *const *const more = tell<Node *const *>(RIDE_KINDS, kinds, ride)) all_made(*more, false, RIDE_FIRST, RIDE_LAST);
    tell(NUMBERS_MANY, self + NUMBERS, own_many);
    for (int32_t i = 0; i < own_many; i++) in<uint32_t *>(self, NUMBERS)[i] = 0;
    return self;
}

// ---- 0x6aed50 ----
// A place asked about: each window that it is in tells, those in it between, until one stops it there.
struct Here {   // (stands in a list, after the one that is asked, so that it may go)
    Node its;
    explicit Here(Node *first) : its{first, first->prev, nullptr} {
        its.prev->next = &its;
        first->prev = &its;
    }
    Node *next() {   // (none at the end: it then stands there no more)
        Node *const one = its.next;
        const bool is_end = !one->next;
        unlink(&its);
        if (is_end) return nullptr;
        put_after(one, &its);
        return one;
    }
    void gone() { unlink(&its); }
};
uint8_t __thiscall place_asked(uint8_t *self, void *asks, const float *place) {
    enum : uint32_t { IS_ON = 0x200000, IS_ON_ANYWAY = 0x20000, PAGE_STOPS = 0x800000, IS_SEEN = 0x20, ASKS_BEHIND = 0x80, ASKS_BEFORE = 0x200, TELLS = 8, GOES_ON = 0x10 };
    enum : uint32_t { BEHIND = 0x4c, BEFORE = 0x64, MOVED_X = 0x8c, MOVED_Y = 0x90 };
    enum Asked : uint32_t { OF_IT = 0, NOT_SEEN = 4, WITHIN = 8, WITHIN_MOVED = 0xc };
    g_repeats_zzzzzzzzzx++;
    const uint32_t how = in(self, HOW);
    const bool is_on = how & IS_ON || !(in(at<void *>(PAGE), HOW) & PAGE_STOPS) || how & IS_ON_ANYWAY;
    if (!(how & IS_SEEN)) {
        ask(asks, NOT_SEEN, self, place);
        return 0;
    }
    if (is_on) ask(asks, OF_IT, self, place);
    float within[2] = {kept((Exact)place[0] - in<float>(self, PLACED_X)), kept((Exact)place[1] - in<float>(self, PLACED_Y))};
    const auto stops = [&](uint32_t when, uint32_t asked, const float *where) {
        if (!(in(self, HOW) & when) || (how & (TELLS | GOES_ON)) == (TELLS | GOES_ON)) return false;
        if (is_on && !(how & TELLS)) ask(asks, asked, self, where);
        return !(how & GOES_ON);
    };
    const auto any_in = [&](uint32_t those, const float *where) {
        Here here(list(self, those));
        while (Node *const one = here.next())
            if (one->value && place_asked((uint8_t *)one->value, asks, where)) {
                here.gone();
                return true;
            }
        return false;
    };
    if (stops(ASKS_BEHIND, WITHIN, within) || any_in(BEHIND, within)) return 1;
    const float moved[2] = {kept((Exact)within[0] - in<float>(self, MOVED_X)), kept((Exact)within[1] - in<float>(self, MOVED_Y))};
    return any_in(BEFORE, moved) || stops(ASKS_BEFORE, WITHIN_MOVED, moved);
}

// ---- 0xbfe920 ----
// Room for numbers on the card: in what there is already, or in some that nobody uses, or in more of it.
struct CardRoom {
    uint32_t table;
    void *held;
    int32_t size;
    uint16_t unknown[2];
    Node link;
    int32_t used, last, users;
    void *rooms;
    int32_t until;
};
static_assert(sizeof(CardRoom) == 0x30 && __builtin_offsetof(CardRoom, used) == 0x1c);
struct RoomPart { int32_t first; CardRoom *in; };
RoomPart *__thiscall card_room_found(uint8_t *self, int32_t many, int32_t size) {
    g_repeats_zzzzzzzzzx++;
    enum At : uint32_t { CARD = 4, ROOMS = 8, PARTLY_USED = 0x24, IN_USE = 0x34 };
    enum : uint32_t { PART_MADE = 0xbdd860, ITS_TABLE = 0xfa5cac, SCREEN_OF = 0x24c, CARD_FLAGS = 0x3c4, NUMBERS_MADE = 0x6c, PLAIN_NUMBERS = 0x65, HOW_USED = 0x208, BY_ITSELF = 0x10 };
    enum : int32_t { LEAST = 4, AT_FIRST = 0x100000, UNTIL = 0x2000 };
    const int32_t bytes = many * size, step = size > LEAST ? size : (int32_t)LEAST;
    const auto free_at = [step](const CardRoom &room) {
        const int32_t last = room.used + step - 1;
        return last - last % step;
    };
    const auto given = [&](CardRoom *room, int32_t from) {
        RoomPart *const part = tell<RoomPart *>(PART_MADE, room->rooms, 8u, 4u);
        part->in = room;
        part->first = from / size;
        room->used = from + bytes, room->last = from;
        room->users++;
        return part;
    };
    const auto each = [self](auto f) {
        for (Node *one = or_none(list(self, PARTLY_USED)); one; one = or_none(one->next))
            if (f((CardRoom *)one->value, one)) return true;
        return false;
    };
    RoomPart *part = nullptr;
    if (each([&](CardRoom *room, Node *) {
            const int32_t from = free_at(*room);
            return bytes <= room->size - from && (part = given(room, from), true);
        }))
        return part;
    if (each([&](CardRoom *room, Node *one) {   // (one that nobody uses, from its beginning)
            if (room->users || bytes > room->size) return false;
            room->used = 0, room->until = UNTIL;
            part = given(room, 0);
            unlink(one);
            put_after(list(self, IN_USE), one);
            return true;
        }))
        return part;
    int32_t all = AT_FIRST;
    while (all < bytes) all *= 2;
    void *const card = in<void *>(self, CARD), *const screen = in<void *>(card, SCREEN_OF);
    void *held;
    const auto made = (uint32_t(__stdcall *)(void *, int32_t, uint32_t, uint32_t, uint32_t, void **, uint32_t))in(*(void **)screen, NUMBERS_MADE);
    if (made(screen, all, (in(card, CARD_FLAGS) >> 1 & BY_ITSELF) | HOW_USED, PLAIN_NUMBERS, 0, &held, 0)) return nullptr;
    CardRoom *const room = (CardRoom *)memory(sizeof(CardRoom));
    if (room) *room = {ITS_TABLE, held, all, {0, 0}, {nullptr, nullptr, room}, 0, 0, 0, self + ROOMS, UNTIL};
    put_after(list(self, IN_USE), &room->link);
    return given(room, 0);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xaab930[] = {0x6a, 0xff, 0x68, 0x10, 0x7d, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZX::TileReached", 0xaab930, first_0xaab930, (&tile_reached), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0xc3ff60[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb0, 0x15, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZX::ShownAtItsTime", 0xc3ff60, first_0xc3ff60, (&shown_at_its_time), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x484880[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZX::PressedOn", 0x484880, first_0x484880, (&pressed_on), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x6b0ea0[] = {0x6a, 0xff, 0x68, 0xf2, 0xe3, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZX::WindowEnded", 0x6b0ea0, first_0x6b0ea0, (&window_ended), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x813910[] = {0x83, 0xec, 0x30, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x12, 0x27, 0xc2, 0xff};
REWRITE("RepeatsZZZZZZZZZX::ShadowPiecePut", 0x813910, first_0x813910, (&shadow_piece_put), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x8d68e0[] = {0x83, 0xec, 0x3c, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x55, 0x89, 0x44, 0x24, 0x40};
REWRITE("RepeatsZZZZZZZZZX::OldLandRead", 0x8d68e0, first_0x8d68e0, (&old_land_read), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x8f9db0[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x57, 0x89, 0x6c, 0x24, 0x2c, 0xe8};
REWRITE("RepeatsZZZZZZZZZX::LandPaidFor", 0x8f9db0, first_0x8f9db0, (&land_paid_for), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x85f4f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZX::InTheWay", 0x85f4f0, first_0x85f4f0, (&in_the_way), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x736d50[] = {0x83, 0xec, 0x20, 0x53, 0x8b, 0xd9, 0x8b, 0x83, 0x94, 0x00, 0x00, 0x00, 0x56, 0x57};
REWRITE("RepeatsZZZZZZZZZX::WayFollowed", 0x736d50, first_0x736d50, (&way_followed), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x419510[] = {0x6a, 0xff, 0x68, 0xd4, 0x64, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZX::OutlinesJoined", 0x419510, first_0x419510, (&outlines_joined), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0xbc34f0[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x44, 0x85, 0xc0, 0x57};
REWRITE("RepeatsZZZZZZZZZX::ModelReadOn", 0xbc34f0, first_0xbc34f0, (&model_read_on), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x844c40[] = {0x6a, 0xff, 0x68, 0x84, 0x0e, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZX::CarsMade", 0x844c40, first_0x844c40, (&cars_made), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0x6aed50[] = {0x83, 0xec, 0x24, 0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x94, 0x00, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZZZZZX::PlaceAsked", 0x6aed50, first_0x6aed50, (&place_asked), &g_repeats_zzzzzzzzzx);
static const uint8_t first_0xbfe920[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x6f, 0x24, 0x83, 0x7d};
REWRITE("RepeatsZZZZZZZZZX::CardRoomFound", 0xbfe920, first_0xbfe920, (&card_room_found), &g_repeats_zzzzzzzzzx);
