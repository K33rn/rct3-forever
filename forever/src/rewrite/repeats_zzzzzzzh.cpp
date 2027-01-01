// A field for a text drawn, water seen at the edge of the land, outlines cut until none bends inward, shadows put on their sheets, a rider's next step, a
// guest who joins a queue, an animal heard, waters that run together (tested by tools/equiv/tests/repeats_zzzzzzzh.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzh;

struct Spot2 { float x, y; };

// ---- 0xc68870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void narrowed_after(TextBlock *&text) {   // its letters again as bytes, in the room behind it
    const auto room = [&text](uint32_t length) { tell(0xbcffe0, (void *)&text, length); };
    const uint32_t length = text->length;
    if (length >= text->room || text->wide[length]) {
        room(length);
        text->wide[text->length] = 0;
    }
    room((text->length + 1) * 3);
    const uint32_t many = text->length;
    const uint16_t *const from = text->wide;
    uint8_t *const to = (uint8_t *)(from + many + 1);
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = (uint8_t)from[i];
    to[i] = 0;
}
void __thiscall field_drawn(uint8_t *self, void *view) {   // and where the next letter goes, now and then, in the one that is written in
    g_repeats_zzzzzzzh++;
    enum : uint32_t { SCREENS = 0x13e6d00, AS_LARGE = 0x13e6d08, DEVICE = 0x108, WRITTEN_IN = 0x190, NOW = 0x19c, SETS = 0xa4, LETTER = 0xfb7e14 };
    enum Field : uint32_t { FLAGS = 0x1c, IS_HIDDEN = 0x80000, WHERE = 0x70, SIZE_OF = 0x6c, FONT = 0xa0, COLOUR = 0xb0, STYLE = 0xb4, STYLES = 0xbc, LARGE = 0xd0, MARK = 0xf0, TEXT = 0xf4, MOST = 0xf8, READER = 0xfc };
    void *const device = in<void *>(at<void *>(SCREENS), DEVICE);
    Rect on;
    ask(self, WHERE, &on, view);
    void *const screens = at<void *>(SCREENS);
    const bool is_written_in = in<void *>(screens, WRITTEN_IN) == self, is_lit = whole((Exact)in<float>(screens, NOW) * 4.0f) % 2 != 0;
    if (in(self, FLAGS) & IS_HIDDEN) return;
    TextBlock *&text = in<TextBlock *>(self, TEXT);
    uint32_t &mark = in(self, MARK);
    if (!is_written_in) {
        if (in(self, READER)) {   // (what it stands for may have changed)
            char *const read = (char *)room_for_many(in(self, MOST) + 1);
            narrowed_after(text);
            ((void *(__cdecl *)(char *, const void *, uint32_t))0xddef30)(read, text->wide + text->length + 1, in(self, MOST));
            read[in(self, MOST)] = 0;
            ask(in<void *>(self, READER), 0, read, in(self, MOST));
            let_go(text);
            text = read ? wide_text(read) : no_wide_text();
            freed(read);
        }
        if (mark > text->length) mark = text->length;
    }
    const float large = in<float>(self, LARGE) == 0 ? at<float>(AS_LARGE) : in<float>(self, LARGE);
    const auto lowered_by = [&]() -> Exact { return (Exact)large * in<float>(in<void *>(self, STYLES), 4); };
    const auto is_lowered = [self] { return tell<uint8_t>(0xbd1420, self + STYLE, 0u) != 0; };
    Spot2 from = {0, 0};
    float to_mark = 0;
    if (text->length) {
        if (is_written_in) {   // (how wide it is up to the mark)
            TextBlock *const all = text;
            all->holders++;
            TextBlock *room;
            text_shared(text, *tell<TextBlock *const *>(0xbd0810, (void *)&text, &room, 0u, mark));
            let_go(room);
            Rect size_room;
            const Rect &size = *ask<const Rect *>(self, SIZE_OF, &size_room, view);
            to_mark = kept((Exact)size.right - size.left);
            text_shared(text, all);
            let_go(all);
        }
        const Exact its_wide = (Exact)on.right - on.left;
        from = {on.left, on.bottom};
        if (to_mark > its_wide) from.x = kept(on.left - ((Exact)to_mark - its_wide + 0.00999999978f));
        if (is_lowered()) from.y = kept(from.y - lowered_by());
        const Spot2 where = from;
        tell(0xc5dae0, self, device, &text, &where, large, in(self, COLOUR), 0u);
    } else if (is_lowered()) from.y = kept(-lowered_by());
    if (!is_written_in || !is_lit) return;
    struct Size { float unknown, high, wide; };
    uint32_t red;
    ask(device, SETS, 0x3cu, *tell<const uint32_t *>(0x402bf0, &red, 1.0f, 0.0f, 0.0f));
    const float mark_x = kept((Exact)from.x + to_mark);
    const Size &size = *tell<const Size *>(0xc65ae0, device, (uint32_t)LETTER);
    const Spot2 where = {kept(mark_x - (Exact)size.wide * 0.5f), kept((Exact)from.y - size.high)};
    ask(device, SETS, 0x13u, in(self, FONT));
    tell(0xbf92c0, device, &where, (uint32_t)LETTER, 1u, 0u, 0u, 0u);
    ask(device, SETS, 0x13u, 0u);
}

// ---- 0xafccc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall waters_cut_at_edge(uint8_t *self, int32_t x, int32_t z, uint8_t is_counted, int32_t *points, int32_t *corners) {   // what one sees of it from the side; or how many points that takes
    g_repeats_zzzzzzzh++;
    struct Point { Place is, faces; uint32_t colour; float u, v; };
    static_assert(sizeof(Point) == 0x24);
    enum : uint32_t { POINTS = 0x4c, CORNERS = 0x50, MANY_POINTS = 0x54, MANY_CORNERS = 0x58, CORNERS_OF = 0x2c, AT_LEFT = 1, AT_RIGHT = 2, AT_FRONT = 4, AT_BACK = 8 };
    static const struct { uint32_t side; uint8_t one, other; float x, z; } SIDES[] = {{AT_LEFT, 0, 2, 1, 0}, {AT_RIGHT, 3, 1, -1, 0}, {AT_FRONT, 0, 1, 0, -1}, {AT_BACK, 2, 3, 0, 1}};
    uint8_t *const grid = grid_known();
    const uint32_t sides = (!x ? AT_LEFT : x == grid[ACROSS] - 1 ? AT_RIGHT : 0) + (!z ? AT_FRONT : z == grid[ALONG] - 1 ? AT_BACK : 0);
    if (!sides) return;
    const float *levels = nullptr;
    int32_t many;
    tell(0xafb160, self, x, z, &levels, &many);
    if (!many) return;
    struct { Place is; uint32_t w; } land[4];
    for (auto &its : land) its.w = NO_NUMBER;
    ask(grid, CORNERS_OF, land, x, z);
    for (const auto &side : SIDES) {
        if (!(sides & side.side)) continue;
        const Place one = land[side.one].is, other = land[side.other].is;
        if (!(*levels < one.y) && !(*levels < other.y)) continue;
        if (is_counted) {
            *points += 4, *corners += 6;
            continue;
        }
        of(0xafb0a0, self);
        static const uint8_t ORDER[] = {0, 1, 2, 2, 1, 3};
        for (const uint8_t corner : ORDER) {
            in<uint16_t *>(self, CORNERS)[in(self, MANY_CORNERS)] = (uint16_t)(in<uint16_t>(self, MANY_POINTS) + corner);
            in(self, MANY_CORNERS)++;
        }
        uint32_t colour;
        tell(0xafa0e0, self, x, z, *levels, &colour);
        const auto put_in = [&](const Place &below, float y, float u) {
            in<Point *>(self, POINTS)[in(self, MANY_POINTS)++] = {{below.x, y, below.z}, {side.x, 0, side.z}, colour, u, y};
        };
        put_in(one, one.y, 0);
        put_in(one, *levels, 0);
        put_in(other, other.y, 1);
        put_in(other, *levels, 1);
    }
}

// ---- 0xce3fe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Outline {
    Spot2 *all;
    int32_t room, many;
    void roomier(int32_t to) { tell(0x46f560, this, to); }
    void added(const Spot2 &more) {
        enum : int32_t { MORE = 0x20 };
        if (many == room) roomier(room + MORE);
        all[many++] = more;
    }
};
struct Outlines { Outline **all; int32_t room, many; };
template <class T> T *none_of() {   // (a list with nothing in it)
    T *const its = (T *)memory(sizeof(T));
    if (its) *its = {};
    return its;
}
struct Heading { float x, y; };
struct Bend {   // how far the way from one corner to the next turns from the way before
    Exact y;
    Heading way;
    Bend(const Spot2 &to, const Spot2 &from) : y((Exact)to.y - from.y), way{kept((Exact)to.x - from.x), kept(y)} {}
    Exact from(const Heading &before) const { return y * before.x - (Exact)before.y * way.x; }
};
Outlines *__fastcall outlines_cut(const Outlines *self) {   // each in parts that bend only outward
    g_repeats_zzzzzzzh++;
    enum : int32_t { MORE_PARTS = 0x10 };
    const float NEXT_TO_NONE = 9.99999975e-05f;
    if (!self->many || !self->all[0]->many) return nullptr;
    Outlines *const parts = none_of<Outlines>();
    for (int32_t i = 0; i < self->many; i++) {
        Outline rest = {};
        tell(0xce35a0, &rest, self->all[i]);
        while (rest.many) {
            if (parts->many == parts->room) tell(0xce2d80, parts, parts->room + MORE_PARTS);
            Outline *const part = none_of<Outline>();
            parts->all[parts->many++] = part;
            const int32_t many = rest.many;
            const Spot2 *const all = rest.all;
            const auto after = [many](int32_t k) { return k + 1 == many ? 0 : k + 1; };
            Spot2 before = all[many - 1], now = all[0];
            Heading way = {kept((Exact)now.x - before.x), kept((Exact)now.y - before.y)};
            int32_t from = 0;   // (the first corner that bends inward)
            for (; from < many; from++) {
                const Spot2 next = all[after(from)];
                const Bend bend(next, now);
                if (bend.from(way) < -NEXT_TO_NONE) break;
                before = now, now = next, way = bend.way;
            }
            int32_t to = from;   // (and how far round from there it can be seen)
            if (from < many && after(from) != from) {
                const Spot2 first = before;
                const Heading first_way = way;
                to = after(from);
                before = now, now = all[to];
                way = {kept((Exact)now.x - before.x), kept((Exact)now.y - before.y)};
                while (to != from) {
                    const int32_t k = after(to);
                    const Spot2 next = all[k];
                    const Bend bend(next, now);
                    const float from_first = kept(((Exact)next.y - first.y) * first_way.x - (Exact)first_way.y * ((Exact)next.x - first.x));
                    if (!(bend.from(way) < NEXT_TO_NONE) || !(from_first < NEXT_TO_NONE)) break;
                    now = next, way = bend.way, to = k;
                }
            }
            if (to == from) {
                tell(0xce35a0, part, &rest);
                break;
            }
            part->added(all[from > 0 ? from - 1 : many - 1]);
            for (int32_t k = from; k != to; k = after(k)) part->added(all[k]);
            part->added(all[to]);
            Outline left = {};
            for (int32_t k = to; k != from; k = after(k)) left.added(all[k]);
            rest.roomier(left.room);
            rest.many = left.many;
            for (int32_t k = 0; k < left.many; k++) rest.all[k] = left.all[k];
            if (left.all) freed(left.all);
        }
        if (rest.all) freed(rest.all);
    }
    return parts;
}

// ---- 0x812650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shadow {
    uint32_t unknown00[2];
    float left, top, right, bottom;   // (on the land)
    float on_left, on_top, on_right, on_bottom;   // (on its sheet)
    struct Sheet *sheet;
    const int32_t *room;
    uint8_t is_old, is_to_be_drawn;
};
struct Sheet { uint32_t unknown00[2]; int32_t wide, high; void *rooms; int32_t many; void *picture; uint32_t unknown1c; };
static_assert(sizeof(Sheet) == 0x20 && offsetof(Shadow, on_left) == 0x18 && offsetof(Shadow, sheet) == 0x28 && offsetof(Shadow, is_old) == 0x30);
enum Shadows : uint32_t { TO_DRAW = 0x8c, ROOM_TO_DRAW = 0x90, MANY_TO_DRAW = 0x94 };
void drawn_later(uint8_t *shadows, Shadow *its) {
    enum : int32_t { AT_FIRST = 0x20 };
    int32_t &many = in<int32_t>(shadows, MANY_TO_DRAW);
    if (many >= in<int32_t>(shadows, ROOM_TO_DRAW)) tell(0x80ebb0, shadows + TO_DRAW, many > 0 ? many * 2 : (int32_t)AT_FIRST);
    in<Shadow **>(shadows, TO_DRAW)[many] = its;
    many++;
    its->is_to_be_drawn = 1;
}
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v > r ? r + 1.0f : r;
}
void __fastcall shadows_put(uint8_t *self) {   // each in a free part of a sheet, then those of a sheet drawn together
    g_repeats_zzzzzzzh++;
    enum : uint32_t { SHEET_WIDE = 0x34, SHEET_HIGH = 0x38, MOST_WIDE = 0x3c, MOST_HIGH = 0x40, SHEETS = 0x44, ROOM_FOR_SHEETS = 0x48, MANY_SHEETS = 0x4c, NEW = 0x5c, MANY_NEW = 0x64 };
    enum : uint32_t { ALL_SHADOWS = 0x130ac58, FOUND = 0x130ac88, IS_LOST = 0x34, IS_SET = 0xa0, SETS = 0xa4, WRITES = 9 };
    const Timed timed(0x130b010);
    int32_t &many_sheets = in<int32_t>(self, MANY_SHEETS);
    const auto sheet = [self](int32_t i) -> Sheet *& { return in<Sheet **>(self, SHEETS)[i]; };
    if (in<int32_t>(self, MANY_NEW) > 0) {
        of(0x80edc0, self);
        for (int32_t i = 0; i < in<int32_t>(self, MANY_NEW); i++) {
            Shadow *const its = in<Shadow **>(self, NEW)[i];
            const auto size = [self](float to, float from, uint32_t most) {
                const int32_t its_size = whole(kept(above(kept(((Exact)to - from) * 2.0f))));
                return its_size > in<int32_t>(self, most) ? in<int32_t>(self, most) : its_size;
            };
            const int32_t wide_is = size(its->right, its->left, MOST_WIDE), high_is = size(its->bottom, its->top, MOST_HIGH);
            const auto is_put_on = [&](Sheet *on) {
                enum : uint32_t { LEFT_IS = 3, TOP_IS, WIDE_IS, HIGH_IS };
                const int32_t *const room = tell<const int32_t *>(0x80e650, on->rooms, its, wide_is, high_is, on->many);
                if (!room) return false;
                on->many++;
                its->sheet = on;
                its->room = room;
                its->on_left = kept((Exact)room[LEFT_IS] / on->wide);
                its->on_top = kept((Exact)room[TOP_IS] / on->high);
                its->on_right = kept((Exact)(room[WIDE_IS] + room[LEFT_IS]) / on->wide);
                its->on_bottom = kept((Exact)(room[HIGH_IS] + room[TOP_IS]) / on->high);
                return true;
            };
            bool is_put = false;
            for (int32_t k = 0; k < many_sheets && !is_put; k++) is_put = is_put_on(sheet(k));
            if (!is_put) {
                if (many_sheets >= in<int32_t>(self, ROOM_FOR_SHEETS)) tell(0x80eb00, self + SHEETS, many_sheets + 1);
                const int32_t k = many_sheets;
                sheet(k) = (Sheet *)made_new(sizeof(Sheet), 0x80e420, in(self, SHEET_WIDE), in(self, SHEET_HIGH));
                is_put_on(sheet(k));
                many_sheets++;
            }
            its->is_old = 0;
            if (!its->is_to_be_drawn) drawn_later(called<uint8_t *>(0x436030), its);
        }
        in(self, MANY_NEW) = 0;
    }
    for (int32_t k = 0; k < many_sheets; k++) {   // (what was on a sheet that was lost)
        if (!ask<uint8_t>(sheet(k)->picture, IS_LOST)) continue;
        int32_t many = 0;
        tell(0x80f690, sheet(k)->rooms, &many);
        for (int32_t i = 0; i < many; i++) {
            Shadow *const its = at<Shadow **>(FOUND)[i];
            if (its->is_to_be_drawn) continue;
            if (!at(ALL_SHADOWS)) {
                void *const room = memory(0x98);
                void *const made = room ? of<void *>(0x811860, room) : nullptr;
                at<void *>(ALL_SHADOWS) = made;
            }
            drawn_later(at<uint8_t *>(ALL_SHADOWS), its);
        }
    }
    int32_t &many_to_draw = in<int32_t>(self, MANY_TO_DRAW);
    if (many_to_draw <= 0) return;
    const float white[4] = {1, 1, 1, 1};
    tell(0x9fbb70, called<void *>(0x425920), white);
    const auto sets = [](uint32_t what) { ask(at<void *>(SCREEN), SETS, (uint32_t)WRITES, what); };
    const uint32_t before = ask(at<void *>(SCREEN), IS_SET, (uint32_t)WRITES);
    sets(0xf);
    of(0x80eee0, self);
    Sheet *on = nullptr;
    int32_t first = 0, i = 0;
    const auto those_drawn = [&] {
        if (i > first) tell(0x811670, on, self + TO_DRAW, first, i);
    };
    for (; i < many_to_draw; i++) {
        Shadow *const its = in<Shadow **>(self, TO_DRAW)[i];
        Sheet *const its_sheet = its->sheet;
        if (its_sheet != on) {
            those_drawn();
            on = its_sheet, first = i;
        }
        its->is_to_be_drawn = 0;
    }
    those_drawn();
    many_to_draw = 0;
    sets(before);
}

// ---- 0x4d3440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall rider_goes_on(uint8_t *self, float time) {   // in to their seat, and out again
    g_repeats_zzzzzzzh++;
    enum : uint32_t { ON = 0x44, WHO = 0x58, POSE = 0x70, STEP = 0xb0, HOW = 0xb4, WHICH_WAY = 0xb8, WAY_AT = 0xbc, VEHICLE = 0x12f4c64, EXIT = 0x140 };
    enum Rider : uint32_t { ENDS = 0, IS_IN = 0x4c, GOES_IN = 0x50, MOVES = 0x54 };
    enum Guest : uint32_t { MAY_RIDE = 0x108 };
    enum Vehicle : uint32_t { MANY_SPOTS = 0x58, WAY_TO = 0x90, SPOT = 0x94, LEAVES_AT = 0x98, FIRST_SEAT = 0x9c, MANY_SEATS = 0xa0 };
    enum Mind : uint32_t { MAY_GO = 0x1c, IS_BUSY = 0x28 };
    enum Step : uint32_t { WAITS = 1, GOES_TO_SEAT, SITS_DOWN, WALKS, STANDS_UP, IS_OUT };
    enum How : uint32_t { BY_SPOTS = 1, BY_EXIT = 5 };
    uint8_t *const vehicle = part_of(self + ON, VEHICLE), *const who = part_of(self + WHO, PERSON);
    if (!who || !ask<uint8_t>(who, MAY_RIDE, 0u, vehicle)) {
        ask(self, ENDS, 1u);
        return;
    }
    uint32_t &step = in(self, STEP);
    const uint32_t &how = in(self, HOW);
    int32_t &spot = in<int32_t>(self, WAY_AT);
    const auto many_spots = [vehicle] { return ask<int32_t>(vehicle, MANY_SPOTS); };
    const auto put_at = [vehicle](void *pose, int32_t which) { ask(vehicle, SPOT, pose, which); };
    const auto mind = [self] { return of<void *>(0x4d24e0, self); };
    const auto begins = [self](uint32_t what, const void *with) { tell(0x4d2800, self, what, with); };
    const auto is_moved = [&] { return ask<uint8_t>(self, MOVES, time) != 0; };
    const auto sits = [&] { begins(0xd, nullptr); };
    switch (step) {
    case GOES_TO_SEAT:
        if (how == BY_SPOTS && spot >= many_spots()) return sits();
        if (!is_moved()) return;
        if (how == BY_SPOTS) {
            step = SITS_DOWN;
            if (!mind() || !ask<uint8_t>(mind(), IS_BUSY)) ask(self, GOES_IN);
        } else if (!ask<uint8_t>(self, IS_IN)) {
            step = WAITS;
            begins(4, nullptr);
        }
        return;
    case SITS_DOWN: {
        if (mind() && ask<uint8_t>(mind(), MAY_GO, time)) return;
        const int32_t which = spot;
        if (which >= many_spots()) return sits();
        put_at(self + POSE, which);
        struct Going { float time; uint32_t unknown04[6], w, unknown20[3], other_w, unknown30[5]; } going;
        static_assert(offsetof(Going, w) == 0x1c && offsetof(Going, other_w) == 0x2c);
        going.time = time;
        going.w = going.other_w = NO_NUMBER;
        if (ask<uint8_t>(vehicle, WAY_TO, &going, spot)) begins(6, &going);
        return;
    }
    case WALKS:
        if (is_moved()) sits();
        return;
    case STANDS_UP: break;
    default: return;
    }
    if (!is_moved()) return;
    Matrix &pose = in<Matrix>(self, POSE);
    if (how == BY_SPOTS) {
        if (spot >= ask<int32_t>(vehicle, FIRST_SEAT)) {
            const int32_t which = spot, many_seats = ask<int32_t>(vehicle, MANY_SEATS), first = ask<int32_t>(vehicle, FIRST_SEAT);
            if (which < many_seats + first) put_at(&pose, which);
        }
        const int32_t which = spot;
        if (which >= 0 && which < many_spots()) {   // (turned to where they go from there)
            Matrix its;
            put_at(&its, which);
            const Place from = pose.place();
            const struct { Place is; uint32_t w; } up = {{0, 1, 0}, NO_NUMBER}, ahead = {{kept((Exact)its[12] - from.x), kept((Exact)its[13] - from.y), kept((Exact)its[14] - from.z)}, NO_NUMBER};
            uint32_t rows[3][4];
            for (auto &row : rows) row[3] = NO_NUMBER;
            tell(0xbed6e0, rows, &up, &ahead);
            for (uint32_t r = 0; r < 3; r++) memcpy(&pose.all[r * 4], rows[r], sizeof(Bits)), pose.all[r * 4 + 3] = 0;
            memcpy(&pose.all[12], &from, sizeof from);
            pose.all[15] = ::ONE;
        }
    } else if (how == BY_EXIT) ask(vehicle, LEAVES_AT, in(self, WHICH_WAY), &pose);
    step = IS_OUT;
    void *const exit = vehicle ? vehicle + EXIT : nullptr;
    tell(0x7a1840, of<void *>(0x4d1880, self), exit);
}

// ---- 0x760810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall queue_joined(uint8_t *self) {   // behind the last who waits, or a path looked for that leads there
    g_repeats_zzzzzzzh++;
    enum : uint32_t { WHERE = 0x80, MOVE = 0xb8, MOVED_FOR = 0xbc, DOES = 0x190, STEP = 0x194, WAITS_FOR = 0x1a4, WAY = 0x198, FOLLOWS = 0x1bc, QUEUE_OF = 0x4f0, QUEUE = 0x1306920, IS_SHUT = 0xe4, MOVES_LAST = 0xfc35d8, ANY_PATH = 0xf6c61c };
    enum Does : uint32_t { NOTHING = 0, GOES = 4, QUEUES = 0x10, STANDS = 0x100 };
    const auto does = [self](uint32_t what, uint32_t step) { tell(0x7cd220, self, what, step); };
    uint8_t *const queue = part_of(self + QUEUE_OF, QUEUE);
    const Place here = in<Place>(self, WHERE);
    void *const paths = called<void *>(0x40a010);
    float high;
    void *square = tell<void *>(0x71b370, paths, &here, &high);
    if (square && (Exact)here.y - high < -2.0f) square = nullptr;
    const uint32_t state = in(self, DOES);
    if (!square && state == GOES) return;
    if (!square && (state == NOTHING || state == STANDS)) {   // (not on a path: to one that is near)
        enum : uint8_t { REACH = 0x10 };
        uint8_t *const grid = grid_known();
        Cell cell;
        tell(0x8bcc90, grid, here.x, here.z, &cell.x, &cell.z);
        const auto least = [](uint8_t v) { return (uint32_t)(v > REACH ? v - REACH : 0); };
        const auto most = [](uint8_t v, uint8_t many) { return (uint32_t)(v < (uint8_t)(many - 1) - REACH ? v + REACH : (uint8_t)(many - 1)); };
        if (tell<uint8_t>(0x71dce0, paths, least(cell.x), least(cell.z), most(cell.x, grid[ACROSS]), most(cell.z, grid[ALONG]))) {
            const uint32_t any_path = ANY_PATH;
            const uint32_t how = any() & 3;
            if (tell(0x7e8100, called<void *>(0x4becf0), &cell, 0u, how, &any_path, 1.0f, 0.5f, 0x1eu, self + WAY)) return does(GOES, 0);
        }
    }
    if (tell<uint8_t>(0x772f40, queue, self)) return;
    does(QUEUES, 0);
    float &moved_for = in<float>(self, MOVED_FOR);
    const float lasts = at<const float[]>(MOVES_LAST)[in(self, MOVE)];
    if (moved_for >= lasts) {
        const float times = kept(below(kept((Exact)moved_for / lasts + 9.99999975e-05f)));
        moved_for = kept(moved_for - (Exact)times * lasts);
    }
    if (in(queue, IS_SHUT)) return does(QUEUES, 3);
    if (of<uint8_t>(0x774230, queue)) {
        tell(0x780b90, queue, self);
        return;
    }
    uint8_t *const last = of<uint8_t *>(0x772b50, queue);
    if (last == self) {
        if (!square) does(NOTHING, 0);
        return;
    }
    if (in(last, DOES) != QUEUES || in(last, STEP)) return;
    const Place there = in<Place>(last, WHERE);
    float high_there = there.y;
    void *const other = tell<void *>(0x71b370, paths, &there, &high_there);
    if (!other || !square || other == square || !(__builtin_fabsl((Exact)high_there - there.y) < 1.0f)) return;
    if (tell<uint8_t>(0x7c61d0, self, square, other, 0u)) {
        refers_to(self + FOLLOWS, last);
        does(QUEUES, 1);
        of(0x7c3100, self);
    } else {
        does(STANDS, 0);
        in<float>(self, WAITS_FOR) = 16;
    }
}

// ---- 0xb83ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall animal_heard(uint8_t *self, uint32_t which, uint8_t is_kept) {   // one of its sounds, from where it is or as loud everywhere; given back when it is to be kept
    g_repeats_zzzzzzzh++;
    struct Kind { void *sound; uint32_t unknown04; float lasts; float least_fast, most_fast, least_loud, most_loud, near_by, far_by; uint32_t how; };
    static_assert(offsetof(Kind, how) == 0x24);
    struct Voice {   // what plays it
        uint32_t unknown00[3];
        uint8_t *part;
        uint8_t is_over, is_ended, is_gone, is_changed;
        float loud;
        uint32_t group, unknown1c[2];
        float fast, as_fast;
        uint32_t unknown2c, since;
        float length;
        uint32_t unknown38;
        float lasts, lasts_now;
        TextBlock *name;
    };
    static_assert(offsetof(Voice, is_over) == 0x10 && offsetof(Voice, group) == 0x18 && offsetof(Voice, fast) == 0x24 && offsetof(Voice, since) == 0x30 && offsetof(Voice, name) == 0x44);
    enum : uint32_t { WHERE = 0x40, IS_EVERYWHERE = 0xbd, VOICE = 0xc, PART_LOUD = 0x58, PART_FAST = 0x5c, NEAR_BY = 0x80, FAR_BY = 0x84, HELD_LOUD = 0x10, HELD_14 = 0x14, HELD_FAR = 0x1c, GROUP_IS_OFF = 0x12f0168, GROUP_LOUD = 0x10edd40 };
    const Kind *const kind = tell<const Kind *>(0xb82be0, self, which, (uint32_t)is_kept);
    if (!kind || !kind->sound) return nullptr;
    void *const sound = kind->sound;
    const auto between = [](float least, float most) { return ((float(__stdcall *)(float, float))0x475230)(least, most); };
    const float loud = between(kind->least_loud, kind->most_loud), fast = between(kind->least_fast, kind->most_fast);
    const uint32_t how = kind->how;
    const float lasts = kind->lasts, near_by = kind->near_by < 0 ? 10 : kind->near_by, far_by = kind->far_by < 0 ? 100 : kind->far_by;
    const bool is_everywhere = self[IS_EVERYWHERE] != 0;
    const uint32_t size = is_kept ? 0x2c : 0x64;
    uint8_t *made;
    if (is_everywhere) made = (uint8_t *)made_new(size, is_kept ? 0x47d3f0 : 0x47cee0, 0u, 1u, sound, how);
    else {
        const Place where = in<Place>(self, WHERE), still = {0, 0, 0};
        made = (uint8_t *)made_new(size, is_kept ? 0x47d570 : 0x47d160, 0u, 0u, sound, &where, &still, how);
        uint8_t *const voice = in<uint8_t *>(made, VOICE), *const part = is_kept ? in<uint8_t *>(voice, VOICE) : voice;
        in<float>(part, NEAR_BY) = near_by;
        in<float>(part, FAR_BY) = far_by;
        if (!is_kept) in<float>(made, HELD_FAR) = kept((Exact)far_by * 1.5f);
    }
    if (is_kept) in<float>(made, HELD_14) = 0.5f, in<float>(made, HELD_FAR) = -1;
    Voice &voice = *(Voice *)(is_kept ? in<void *>(made, VOICE) : made);
    {
        const Text name(wide_text("AnimalSound"));
        text_shared(voice.name, name.block);
    }
    voice.fast = fast;
    in<float>(voice.part, PART_FAST) = kept((Exact)fast * voice.as_fast);
    voice.since = 0;
    voice.lasts_now = kept((Exact)voice.length / fast);
    if (is_kept) {
        in<float>(made, HELD_LOUD) = loud;
        return made;
    }
    voice.loud = loud;
    in<float>(voice.part, PART_LOUD) = at<const uint32_t[]>(GROUP_IS_OFF)[voice.group] ? 0 : kept((Exact)loud * at<const float[]>(GROUP_LOUD)[voice.group]);
    voice.is_changed = 1;
    if (lasts > 0) {
        voice.lasts = lasts;
        return nullptr;
    }
    voice.is_over = 1;
    if (!voice.group) voice.is_gone = 1;
    else if (!voice.is_ended) {
        tell(0xce4770, voice.part, voice.part + 0x50);
        voice.is_ended = 1;
        voice.since = 0;
    }
    return nullptr;
}

// ---- 0x95bc10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
float __thiscall waters_joined(uint8_t *self, const void *from, uint32_t *which) {   // a water let in from the edge, that becomes part of one as high or higher that it meets; how high it is then
    g_repeats_zzzzzzzh++;
    struct Shore { uint32_t x, z; uint16_t side, unknown; float high; };
    struct Point { uint32_t unknown; float high; uint32_t more[2]; };
    struct Edge { uint32_t unknown; uint16_t one, other; uint32_t more[2]; };
    struct Face { uint16_t points[3], beyond, water; uint8_t flags, side; float high; };
    struct Reached { uint16_t face, unknown; float high; };
    struct Water { int32_t many; float high; };
    static_assert(sizeof(Point) == 0x10 && sizeof(Edge) == 0x10 && sizeof(Face) == 0x10 && sizeof(Reached) == 8);
    enum : uint32_t { POINTS = 0, EDGES = 8, MANY_EDGES = 0x10, FACES = 0x14, MANY_FACES = 0x1c, HAS_CHANGED = 0x34, WATERS = 0x5c, ROOM_FOR_WATERS = 0x60, MANY = 0x133b4b8, ALL = 0x133b4c0, ROOM = 0x133b4c4, MORE = 0x200, NONE = 0xffff, IS_WET = 1 };
    enum Side : uint32_t { LEFT_SIDE, RIGHT_SIDE, FRONT_SIDE, BACK_SIDE };
    const Shore &shore = *(const Shore *)from;
    const uint8_t *const grid = grid_known();
    const uint32_t across = grid[ACROSS], along = grid[ALONG];
    const auto water = [self](uint32_t i) -> Water & { return in<Water *>(self, WATERS)[i]; };
    const int32_t room = in<int32_t>(self, ROOM_FOR_WATERS);
    if ((int32_t)*which >= room) {
        const int32_t wanted = (int32_t)(*which + 4) & ~3;
        tell(0x95a210, self + WATERS, wanted);
        for (int32_t i = room; i < wanted; i++) water(i).many = 0;
    }
    water(*which).high = shore.high;
    uint16_t now = (uint16_t)*which;
    float high = shore.high;
    uint32_t corner;   // (counted round the edge, two to each square)
    switch (shore.side) {
    case FRONT_SIDE: corner = (uint16_t)(shore.x * 2); break;
    case RIGHT_SIDE: corner = (uint16_t)(shore.z + across) * 2; break;
    case BACK_SIDE: corner = ((uint16_t)(across * 2 - shore.x) + along) * 2 - 2; break;
    case LEFT_SIDE: corner = (uint16_t)((along + across) * 2 - shore.z) * 2 - 2; break;
    default: corner = (uint32_t)(uintptr_t)which;
    }
    int32_t &many = at<int32_t>(MANY);
    const auto reached = [&](uint16_t face) {
        if (many >= at<int32_t>(ROOM)) tell(0x95a2c0, &at(ALL), many + MORE);
        Reached &its = at<Reached *>(ALL)[many];
        its.face = face;
        its.high = high;
        many++;
    };
    const auto edge_between = [self](uint32_t one, uint32_t other) -> uint16_t { return tell<uint16_t>(0x95a570, self, one, other); };
    const auto edge = [self](uint32_t i) -> const Edge & { return in<const Edge *>(self, EDGES)[i]; };
    const auto face = [self](uint32_t i) -> Face & { return in<Face *>(self, FACES)[i]; };
    const auto is_below = [&](uint16_t point) { return in<const Point *>(self, POINTS)[point].high < high; };
    reached(edge(edge_between(corner, corner + 1)).one);
    while (many) {
        const Reached next_one = at<const Reached *>(ALL)[--many];
        high = next_one.high;
        Face &its = face(next_one.face);
        if (its.flags & IS_WET) {
            if (high == its.high) {
                if (its.water == now) continue;
                if (its.water != *which) now = its.water;
            } else if (its.high > high) now = its.water, high = its.high;
        }
        self[HAS_CHANGED] = 1;
        its.high = high;
        if (its.water != NONE) water(its.water).many--;
        its.flags = IS_WET;
        its.water = now;
        water(now).many++;
        for (uint32_t k = 0; k < 3; k++)
            if (is_below(its.points[k])) its.flags |= 2 << k;
        static const uint8_t SIDES[] = {1, 3, 2};
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t k_next = (k + 1) % 3;
            if (!(its.flags & (2 << k | 2 << k_next))) continue;
            const uint16_t over = edge_between(its.points[k], its.points[k_next]);
            uint16_t next = NONE;
            if (over < in<int32_t>(self, MANY_EDGES)) {
                next = edge(over).one;
                if (next == next_one.face) next = edge(over).other;
            }
            const int32_t many_faces = in<int32_t>(self, MANY_FACES);
            if (next < many_faces) {
                reached(next);
                continue;
            }
            if (its.side != SIDES[k] || its.beyond >= many_faces) continue;   // (where the land ends, what it is joined to)
            const Face &joined = face(its.beyond);
            uint16_t one = NONE, other = NONE;
            switch (joined.side) {
            case 1: one = joined.points[0], other = joined.points[1]; break;
            case 2: one = joined.points[0], other = joined.points[2]; break;
            case 3: one = joined.points[1], other = joined.points[2]; break;
            }
            if (is_below(one) || is_below(other)) reached(joined.beyond);
        }
    }
    *which = now;
    return high;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc68870[] = {0x6a, 0xff, 0x68, 0xcb, 0x2a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZH::FieldDrawn", 0xc68870, first_0xc68870, (&field_drawn), &g_repeats_zzzzzzzh);
static const uint8_t first_0xafccc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZH::WatersCutAtEdge", 0xafccc0, first_0xafccc0, (&waters_cut_at_edge), &g_repeats_zzzzzzzh);
static const uint8_t first_0xce3fe0[] = {0x6a, 0xff, 0x68, 0xe8, 0x74, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZH::OutlinesCut", 0xce3fe0, first_0xce3fe0, (&outlines_cut), &g_repeats_zzzzzzzh);
static const uint8_t first_0x812650[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x56, 0xd1, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZH::ShadowsPut", 0x812650, first_0x812650, (&shadows_put), &g_repeats_zzzzzzzh);
static const uint8_t first_0x4d3440[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZH::RiderGoesOn", 0x4d3440, first_0x4d3440, (&rider_goes_on), &g_repeats_zzzzzzzh);
static const uint8_t first_0x760810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZH::QueueJoined", 0x760810, first_0x760810, (&queue_joined), &g_repeats_zzzzzzzh);
static const uint8_t first_0xb83ae0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xbf, 0x88, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZH::AnimalHeard", 0xb83ae0, first_0xb83ae0, (&animal_heard), &g_repeats_zzzzzzzh);
static const uint8_t first_0x95bc10[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x72, 0xe4, 0xaa, 0xff};
REWRITE("RepeatsZZZZZZZH::WatersJoined", 0x95bc10, first_0x95bc10, (&waters_joined), &g_repeats_zzzzzzzh);
