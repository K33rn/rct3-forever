// Land bought and sold square by square, a group of guests made with those who are in it, shadows drawn many at once, a shape cut at a height,
// the land's shadow made, the ground's heights changed for good, a row of track looked at along the land (tested by
// tools/equiv/tests/repeats_zzzzzzu.inc).
#include "card_buffers.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzu;

struct Spot { float x, y, z; uint32_t none = NO_NUMBER; };
void *there_or_made(uint32_t kept_at, uint32_t maker) { return at(kept_at) ? at<void *>(kept_at) : called<void *>(maker); }
int32_t at_least_none(int32_t v) { return v < 0 ? 0 : v; }
int32_t lesser(int32_t one, int32_t other) { return one > other ? other : one; }

void linked_after(Node *head, Node *node) {
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}

// ---- 0x702400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall land_dealt_in(uint8_t *self, const float *pointer) {   // the squares under the pointer, by what the window is set to
    g_repeats_zzzzzzu++;
    enum : uint32_t { WAY = 0x124, SQUARES = 0x24, COSTS = 0x6c, OVERLAY = 0x12f468c, FOR_LAND = 2 };
    enum : uint8_t { FOR_SALE = 1, IS_OURS = 2, IS_ABOVE_ONLY = 4, IS_BUILT_ON = 0x20, IS_KEPT = 0x40 };
    enum : uint32_t { LAND_BOUGHT = 1, ABOVE_BOUGHT, LAND_SOLD, ABOVE_SOLD, NOT_OURS, OURS, ABOVE_OURS, LAND_FOR_SALE, ABOVE_FOR_SALE, KEPT };
    struct Square { uint8_t unknown[0x12], flags, unknown13[5]; };
    static_assert(sizeof(Square) == 0x18);
    uint8_t *const camera = camera_now();
    void *const page = at<void *>(PAGE);
    const auto across = [](float its, Exact size) { return kept((((Exact)its + its) - size) / size); };
    Spot from, way, met;
    float distance;
    uint8_t x_there, z_there, side;
    const float down = across(pointer[1], high(page));
    tell(0xcd79c0, camera, across(pointer[0], wide(page)), down, &from, &way);
    uint8_t *const grid = grid_known();
    if (!tell<uint8_t>(0x8c5360, grid, &from, &way, &distance, &met, &x_there, &z_there, &side, 0u)) return;
    int32_t left, top, right, bottom, spent = 0;
    bool is_too_much = false;
    tell(0x702110, self, (uint32_t)x_there, (uint32_t)z_there, &left, &top, &right, &bottom);
    for (int32_t z = top; z <= bottom; z++)
        for (int32_t x = left; x <= right; x++) {
            const uint32_t deal = in(self, WAY);
            if (deal < LAND_BOUGHT || deal > KEPT) continue;
            const auto flags = [&]() -> uint8_t & { return in<Square *>(grid, SQUARES)[grid[ACROSS] * (uint8_t)z + (uint8_t)x].flags; };
            const auto changed = [&] { tell(0x7036e0, called<void *>(0x7048e0), x, z, x + 1, z + 1); };
            if (deal <= ABOVE_SOLD) {
                const bool is_bought = deal <= ABOVE_BOUGHT, is_above = deal == ABOVE_BOUGHT || deal == ABOVE_SOLD;
                const uint8_t now = flags(), wanted = is_bought ? FOR_SALE : IS_OURS, given = is_bought ? IS_OURS : FOR_SALE;
                if ((now & (FOR_SALE | IS_OURS)) != wanted || !(now & IS_ABOVE_ONLY) == is_above) continue;
                if (deal == LAND_SOLD && now & IS_BUILT_ON) continue;
                static const uint32_t COST_OF[] = {0, 2, 1, 3};
                const auto cost = [&] { return in<int32_t>(the_park(), COSTS + COST_OF[deal - 1] * 4); };
                const int32_t asked = cost();
                if (!tell<uint8_t>(0x6bce00, the_park(), asked, (uint32_t)FOR_LAND, 0u, 0u)) {
                    is_too_much = true;
                    continue;
                }
                flags() = (flags() & ~(wanted | IS_ABOVE_ONLY)) | given | (is_above ? IS_ABOVE_ONLY : 0);
                changed();
                spent += cost();
                continue;
            }
            const bool is_ours = deal == OURS || deal == ABOVE_OURS, is_for_sale = deal == LAND_FOR_SALE || deal == ABOVE_FOR_SALE, is_above = deal == ABOVE_OURS || deal == ABOVE_FOR_SALE;
            const auto set = [&](uint8_t flag, bool is) { flags() = is ? flags() | flag : flags() & ~flag; };
            set(FOR_SALE, is_for_sale);
            if (is_ours || !(flags() & IS_BUILT_ON)) set(IS_OURS, is_ours);
            set(IS_ABOVE_ONLY, is_above);
            set(IS_KEPT, deal == KEPT);
            changed();
        }
    tell(0x4944d0, there_or_made(OVERLAY, 0x494470), left, top, right, bottom);
    if (spent) of(0x6c33c0, (void *)(uintptr_t)spent);
    if (is_too_much) of(0x6bdf10, the_park());
}

// ---- 0x781da0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall guests_made(int32_t kind) {   // a group of them; none when there is nowhere to come in
    g_repeats_zzzzzzu++;
    enum : uint32_t { CHANCES = 0x1306568, FAMOUS_ONES = 0x13064a4, LESSON = 0x1103a68, IS_LESSON = 0x14, GROUP_SIZE = 0x210, KIND = 0x44, IS_READY = 0x48, FAMOUS_ONE = 0x68, COLOURS = 0xc0 };
    enum : int32_t { ONE_OF_ONE = 0, ONE_OF_OTHER, PAIR_YOUNG, PAIR, FRIENDS_YOUNG, FRIENDS, FAMILY, ONE_WITH_CHILDREN, COMES_FAMOUS = 10, KINDS };
    enum : uint8_t { CHILD, YOUNG, GROWN };
    enum : uint32_t { CHILD_IS_FIRST = 0, YOUNG_IS_FIRST, GROWN_IS_FIRST, FIRST_LEADS, ARE_UNLIKE, HAS_ONE_PARENT };
    uint32_t how = 0;
    const uint32_t where = of(0x758b50, &how);
    if (!where) return nullptr;
    if (!at(CHANCES))
        if (void *const room = memory(0xb8)) tell(0x771670, room, 0u, 0u, 0u);   // (it keeps itself)
    void *const chances = at<void *>(CHANCES);
    void *famous = nullptr;
    if (kind < 0 || kind >= KINDS) {
        famous = of<void *>(0x742280, at<void *>(FAMOUS_ONES));
        if (famous) kind = COMES_FAMOUS;
        else if (at(LESSON) && called<uint8_t *>(0x40ee10)[IS_LESSON]) kind = ~any() & 1;
        else kind = of<int32_t>(0x7714d0, chances);
    }
    void *const group = made_new(GROUP_SIZE, 0x77e690, 0u, 0u, 0u);
    in<int32_t>(group, KIND) = kind;
    refers_to((uint8_t *)group + FAMOUS_ONE, famous);
    made_known(group);
    const auto chance = [chances](uint32_t which) { return tell<uint8_t>(0x771530, chances, which) != 0; };
    const auto guest = [&](uint8_t age, uint32_t look) { return ((uint8_t * (__fastcall *)(uint8_t, uint8_t, uint32_t, uint32_t))0x76d240)(age, (uint8_t)look, where, how); };
    const auto joins = [group](uint8_t *who) { tell(0x77f960, group, who); };
    const auto leads = [group](uint8_t *who) { tell(0x777180, group, who); };
    const auto one_leads = [&](uint8_t *first, uint8_t *second) { leads(!first ? second : !second ? first : chance(FIRST_LEADS) ? first : second); };
    const auto dressed_alike = [&](uint8_t *first, uint8_t *second) {
        if (!chance(ARE_UNLIKE)) second[COLOURS] = ((uint8_t(__fastcall *)(uint8_t))0x772b90)(first[COLOURS]);
    };
    const auto seldom_most = [](int32_t many, int32_t most) { return many > most && luck() < 0.5f ? many - 1 : many; };
    switch (kind) {
        case ONE_OF_ONE:
        case ONE_OF_OTHER: {
            const bool is_first = chance(kind + YOUNG_IS_FIRST);
            joins(guest(kind == ONE_OF_ONE ? YOUNG : GROWN, !is_first));
            break;
        }
        case PAIR_YOUNG:
        case PAIR: {
            const uint8_t age = kind == PAIR_YOUNG ? YOUNG : GROWN;
            uint8_t *const first = guest(age, 0), *const second = guest(age, 1);
            joins(first);
            joins(second);
            dressed_alike(first, second);
            leads(chance(FIRST_LEADS) ? first : second);
            break;
        }
        case FRIENDS_YOUNG:
        case FRIENDS: {
            const bool are_young = kind == FRIENDS_YOUNG;
            int32_t many = any() % 4 + 2;
            if (!are_young) many = seldom_most(many, 4);
            uint8_t *last[2] = {};
            for (; many > 0; many--) {
                const uint32_t look = !chance(are_young ? YOUNG_IS_FIRST : GROWN_IS_FIRST);
                joins(last[look] = guest(are_young ? YOUNG : GROWN, look));
            }
            one_leads(last[0], last[1]);
            break;
        }
        case FAMILY: {
            uint8_t *parents[2] = {};
            if (chance(HAS_ONE_PARENT)) {
                const uint32_t look = !(any() & 1);
                joins(parents[look] = guest(GROWN, look));
            } else {
                for (uint32_t look = 0; look < 2; look++) parents[look] = guest(GROWN, look);
                for (uint8_t *const one : parents) joins(one);
                if (parents[0] && parents[1]) dressed_alike(parents[0], parents[1]);
            }
            for (int32_t many = any() % 4 + 1; many > 0; many--) {
                uint8_t *const child = guest(CHILD, ~any() & 1);
                if (parents[0] && parents[1]) child[COLOURS] = ((uint8_t(__fastcall *)(uint8_t, uint8_t))0x772bb0)(parents[0][COLOURS], parents[1][COLOURS]);
                else {   // one of a parent's two, and one of its own
                    const uint8_t from_parent = (parents[0] ? parents[0] : parents[1])[COLOURS] & 0xc;
                    child[COLOURS] = (any() & 3) | from_parent;
                }
                joins(child);
            }
            one_leads(parents[0], parents[1]);
            break;
        }
        case ONE_WITH_CHILDREN: {
            uint8_t *const parent = guest(GROWN, ~any() & 1);
            joins(parent);
            for (int32_t many = seldom_most(any() % 4 + 1, 3); many > 0; many--) {
                const uint32_t look = !chance(CHILD_IS_FIRST);
                joins(guest(CHILD, look));
            }
            leads(parent);
            break;
        }
        case COMES_FAMOUS:
            if (tell<uint8_t>(0x7453a0, famous, where, how)) break;
            deleted(group);
            return nullptr;
    }
    if (in<int32_t>(group, KIND) != COMES_FAMOUS) of(0x776da0, group);
    if (how && in(group, IS_READY)) of(0x77dd90, group);
    if (in(group, IS_READY)) of(0x773ad0, group);
    return group;
}

// ---- 0x97bce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
__attribute__((noinline)) void corners_moved(int32_t many, const void *by, const void *from, void *to, uint32_t colour) {   // (how many in eax)
    const struct { uint32_t colour; void *to; uint32_t function; } given = {colour, to, 0x97aca0}, *more = &given;
    __asm__ volatile("pushl (%%esi)\n\tpushl 4(%%esi)\n\tcall *8(%%esi)" : "+a"(many), "+c"(by), "+d"(from), "+S"(more) : : "memory", "cc");
}
void __fastcall shadows_drawn(uint8_t *self) {   // those of a kind as one, or in as many lots as they need; then there are none
    g_repeats_zzzzzzu++;
    enum : uint32_t { LOOK = 0x1c, TEXTURE = 0x30, IS_WAITING = 0x40, LOTS = 0x4c, LOTS_MANY = 0x50, DEVICE = 0x13d0db8, DRAWS_WITH = 0xac, ITS_STATS = 0x1408b88, SCENE = 0x78, IS_QUICK = 0x1340ba1, AS_MANY_AS_THERE_ARE = 0x40000000 };
    enum : int32_t { MOST = 0x10000 };
    enum : uint32_t { WHITE = 0xffffff };
    struct Corner { uint8_t unknown[0x24]; };
    struct Shape { uint8_t unknown[0x18]; int32_t corners, indices; const void *points; const struct { uint16_t number, unknown; } *order; };
    struct Shadow { float place[16], strength; uint32_t shade; const Shape *shape; uint32_t unknown; };
    struct Lot { int32_t is_used; uint32_t unknown4, which[2], unknown10[9]; const Shadow *all; int32_t many; uint32_t unknown3c; int32_t corners, indices; uint32_t unknown48[4]; };
    static_assert(sizeof(Shadow) == 0x50 && sizeof(Lot) == 0x58 && offsetof(Lot, all) == 0x34);
    const uint32_t texture = of(0xcc1c60, in<void *>(self, TEXTURE));
    const uint32_t look = in(self, LOOK), one = 1, none = 0;
    void *const device = at<void *>(DEVICE);
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t begun = tell(0x499160, state, &look, &one, &none, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, DRAWS_WITH, texture, begun);
    of(0xcd6480, (void *)(uintptr_t)ITS_STATS);
    const auto put = [](Corner *to, const Lot &lot, int32_t first, int32_t end, auto coloured) {   // the end of them
        for (int32_t i = first; i < end; i++) {
            const Shadow &shadow = lot.all[i];
            const uint32_t strength = shadow.strength <= 0.0f ? 0 : shadow.strength >= 1.0f ? 0xfe : whole((Exact)shadow.strength * 254.0f);
            const uint32_t colour = coloured(strength, shadow.shade);
            const Shape &shape = *shadow.shape;
            if (at<uint8_t>(IS_QUICK)) ((void(__cdecl *)(void *, const void *, int32_t, const void *, uint32_t))0x97abd0)(to, shape.points, shape.corners, &shadow, colour);
            else corners_moved(shape.corners, &shadow, shape.points, to, colour);
            to += shadow.shape->corners;
        }
        return to;
    };
    const auto put_in_order = [](uint16_t *to, const Lot &lot, int32_t first, int32_t end) {
        uint16_t before = 0;
        for (int32_t i = first; i < end; i++) {
            const Shape *const &shape = lot.all[i].shape;
            for (int32_t k = 0; k < shape->indices; k++) *to++ = shape->order[k].number + before;
            before += shape->corners;
        }
    };
    for (int32_t i = 0; i < in<int32_t>(self, LOTS_MANY); i++) {
        Lot &lot = in<Lot *>(self, LOTS)[i];
        if (lot.is_used <= 0 || lot.many <= 0) continue;
        tell(0x9f8b40, in<void *>(called<void *>(0x425920), SCENE), lot.which[0], lot.which[1]);
        if (lot.corners <= MOST && lot.indices <= MOST) {
            void *const corners = card_vertices(lot.corners);
            Corner *const to = card_opened<Corner>(corners, lot.corners);
            if (to) {
                put(to, lot, 0, lot.many, [](uint32_t strength, uint32_t shade) { return ((strength << 8 | shade) << 8 | shade) << 8 | shade; });
                card_closed(corners);
            }
            void *const numbers = card_numbers(lot.indices);
            uint16_t *const order = card_opened<uint16_t>(numbers, lot.indices);
            if (order) {
                put_in_order(order, lot, 0, lot.many);
                card_closed(numbers);
            }
            if (to && order) card_shown(corners, numbers, lot.indices, ITS_STATS);
            card_dropped(corners);
            card_dropped(numbers);
        } else
            for (int32_t first = 0, end; first < lot.many; first = end) {
                int32_t corners_many = 0, indices_many = 0;
                for (end = first; end < lot.many; end++) {
                    const Shape &shape = *lot.all[end].shape;
                    if (corners_many + shape.corners > MOST || indices_many + shape.indices > MOST) break;
                    corners_many += shape.corners, indices_many += shape.indices;
                }
                void *const corners = card_vertices(corners_many);
                Corner *const to = card_opened<Corner>(corners, corners_many);
                if (to) put(to, lot, first, end, [](uint32_t strength, uint32_t) { return strength << 24 | WHITE; });
                card_closed(corners);
                void *const numbers = card_numbers(indices_many);
                uint16_t *const order = card_opened<uint16_t>(numbers, indices_many);
                if (order) put_in_order(order, lot, first, end);
                card_closed(numbers);
                if (to && order) card_shown(corners, numbers, AS_MANY_AS_THERE_ARE, ITS_STATS);
                card_dropped(corners);
                card_dropped(numbers);
            }
        lot.many = lot.corners = lot.indices = 0;
    }
    in(self, IS_WAITING) = 0;
}

// ---- 0xce36a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Cut {   // a shape cut by a level plane: which side each corner is on, and the lines of the cut
    struct Shape { uint8_t unknown[0x20]; uint32_t corners, triangles; const float (*places)[4]; const uint16_t (*all)[3]; };
    struct Side { int16_t side; uint16_t number; };   // (its number among those just there)
    struct Line { uint16_t from, to; uint32_t unknown; };
    struct Point { uint32_t x; float z; };
    template <class T> struct List { T *all; uint32_t room, many; };
    const Shape *shape;
    float height;
    uint16_t *first_made, *second_made;
    Side *sides;
    List<uint32_t> points;
    List<Line> lines;
    List<Point> level;
    List<uint32_t> unknown38;
};
static_assert(offsetof(Cut, lines) == 0x20 && offsetof(Cut, level) == 0x2c && sizeof(Cut) == 0x44);
Cut *__thiscall cut_at(Cut *self, const Cut::Shape *shape, float height) {
    g_repeats_zzzzzzu++;
    enum : uint32_t { MORE_LINES = 0x100, MORE_POINTS = 0x80, NOT_THERE = 0xffff };
    self->shape = shape, self->height = height;
    self->first_made = (uint16_t *)room_for_many(shape->corners * 2);
    self->second_made = (uint16_t *)room_for_many(shape->corners * 2);
    self->sides = (Cut::Side *)room_for_many(shape->corners * sizeof(Cut::Side));
    self->points = {}, self->lines = {}, self->level = {}, self->unknown38 = {};
    memset(self->first_made, 0xff, shape->corners * 2);
    memset(self->second_made, 0xff, shape->corners * 2);
    for (uint32_t i = 0; i < shape->corners; i++) {
        const float *const place = shape->places[i];
        Cut::Side &side = self->sides[i];
        if (__builtin_fabsl((Exact)place[1] - self->height) < 9.99999975e-05f) {
            side.side = 0, side.number = (uint16_t)self->level.many;
            if (self->level.many == self->level.room) tell(0x46f560, &self->level, self->level.room + MORE_POINTS);
            self->level.all[self->level.many++] = {*(const uint32_t *)place, place[2]};
        } else side.side = place[1] < self->height ? -1 : 1, side.number = NOT_THERE;
    }
    for (uint32_t t = 0; t < shape->triangles; t++) {
        const uint16_t *const corners = shape->all[t];
        const uint16_t its[3] = {corners[0], corners[1], corners[2]};
        const Cut::Side *const sides = self->sides;
        const auto side = [&](uint32_t i) { return sides[its[i % 3]].side; };
        const auto lines_now = [self] { return (uint32_t)(uint16_t)self->lines.many; };
        const auto line = [self](uint32_t from, uint32_t to) {
            if (self->lines.many == self->lines.room) tell(0xce2ef0, &self->lines, self->lines.room + MORE_LINES);
            Cut::Line &made = self->lines.all[self->lines.many++];
            made.from = (uint16_t)from, made.to = (uint16_t)to;
        };
        if (!side(0) + !side(1) + !side(2) > 1) {   // it has an edge that is level
            for (uint32_t i = 0; i < 3; i++)
                if (!side(i) && !side(i + 1)) tell(0xce32b0, self, (uint32_t)its[i], (uint32_t)its[(i + 1) % 3], (uint32_t)its[(i + 2) % 3]);
            continue;
        }
        uint32_t cut[3];   // where each edge is, from its corner to the next
        for (uint32_t i = 0; i < 3; i++) cut[i] = side(i) * side(i + 1) < 0 ? (uint16_t)tell(0xce3450, self, (uint32_t)its[i], (uint32_t)its[(i + 1) % 3], lines_now()) : (uint32_t)NOT_THERE;
        const auto is_cut = [&](uint32_t i) { return cut[i % 3] != NOT_THERE; };
        const auto turned = [&](uint32_t corner, uint32_t out, uint32_t in) { side(corner) > 0 ? line(out, in) : line(in, out); };
        bool is_done = false;
        for (uint32_t i = 1; i <= 3 && !is_done; i++)   // two edges, about the corner that is alone
            if (is_cut(i - 1) && is_cut(i)) turned(i, cut[i % 3], cut[i - 1]), is_done = true;
        for (uint32_t i = 0; i < 3 && !is_done; i++)   // one, and the corner across from it
            if (is_cut(i)) {
                if (!side(i + 2)) turned(i, cut[i], tell(0xce3160, self, (uint32_t)its[(i + 2) % 3], lines_now()));
                is_done = true;
            }
    }
    return self;
}

// ---- 0x8c7030 ------------------------------------------------------------------------------------------------------------------------------------------------------------
__attribute__((noinline)) void *squares_in_order(uint32_t wide, uint32_t deep) {   // the triangles of so many squares (how deep in eax)
    const struct { uint32_t wide, function; } given = {wide, 0x8be480}, *more = &given;
    __asm__ volatile("pushl (%%esi)\n\tcall *4(%%esi)" : "+a"(deep), "+S"(more) : : "ecx", "edx", "memory", "cc");
    return (void *)(uintptr_t)deep;
}
uint8_t *__thiscall land_shadow_made(uint8_t *self, uint32_t wide, uint32_t deep, uint32_t square_wide, uint32_t square_deep, uint8_t is_plain) {
    g_repeats_zzzzzzu++;
    enum : uint32_t { TILES_WIDE = 0x3c, TILES_DEEP = 0x3d, TILES = 0x40, SHADES = 0x44, MARKS = 0x48, ROOMS = 0x4c, ROWS = 0x60, IS_PLAIN = 0x70, SUN = 0x90, LIBRARY_THING = 0xe8, ALL_SHADES = 0x1311618, ALL_MARKS = 0x1311620, IS_WHOLE = 0x1106dc1, EACH = 0x20 };
    enum : uint32_t { FULL = 5, WITH_NO_COLOUR = 0x205, PLACES_ONLY = 0x1201 };
    struct Tile {
        uint8_t left, top, right, bottom;
        uint32_t unknown4, unknown8;
        void *shown;
        void *shades, *marks;
        void *first_dark, *second_dark;
        uint8_t first_many, second_many;
        void *first_places, *second_places, *is_dark;
        uint32_t unknown30;
    };
    static_assert(sizeof(Tile) == 0x34);
    const auto cleared = [](uint32_t bytes) { return memset(room_for_many(bytes), 0, bytes); };
    tell(0x8c5250, self, wide, deep, square_wide, square_deep);
    self[IS_PLAIN] = is_plain;
    in(self, 0) = 0xf7abf8;
    in(self, 0x68) = in(self, 0x6c) = 0;
    for (uint32_t i = 0; i < 5; i++) in(self, 0x9c + i * 0x10) = NO_NUMBER;
    in(self, SHADES) = at(ALL_SHADES);
    in(self, MARKS) = at(ALL_MARKS);
    for (uint32_t i = 0; i < 2; i++) in<void *>(self, ROOMS + i * 4) = room_for_many(in(self, SHADES) << 6);
    in<float>(self, 0x88) = 0.925f;
    for (uint32_t i = 0; i < 4; i++) in(self, 0x74 + i * 4) = 0;
    self[0x84] = 0;
    const Exact x = kept(1), y = kept(0), z = kept(0.5f), by = 1.0f / root(squared<12>(x, y, z));
    in<Place>(self, SUN) = {kept(x * by), kept(y * by), kept(z * by)};
    of(0x8bfb10, self);
    {
        Found thing;
        tell(0x403f30, &thing, words(at<uint8_t>(IS_WHOLE) ? 0xf7ac58 : 0xf7ac44), 0x13113f8u, 1u);
        in<void *>(self, LIBRARY_THING) = thing.its;
    }
    const auto tiles_for = [](uint8_t squares) { return (uint8_t)((squares + EACH - 1) / EACH); };
    self[TILES_DEEP] = tiles_for((uint8_t)deep), self[TILES_WIDE] = tiles_for((uint8_t)wide);
    in<void *>(self, TILES) = room_for_many(self[TILES_DEEP] * self[TILES_WIDE] * sizeof(Tile));
    for (uint32_t i = 0; i < 2; i++) in<void *>(self, ROWS + i * 4) = room_for_many(self[TILES_DEEP] * 4);
    const uint8_t wides[2] = {EACH, (uint8_t)(wide - (self[TILES_WIDE] - 1) * EACH)}, deeps[2] = {EACH, (uint8_t)(deep - (self[TILES_DEEP] - 1) * EACH)};   // (the last ones)
    void *orders[4];
    for (uint32_t i = 0; i < 4; i++) orders[i] = squares_in_order(wides[i & 1], deeps[i >> 1]);
    const uint32_t form = self[IS_PLAIN] ? FULL : WITH_NO_COLOUR;
    uint32_t number = 0;
    for (uint8_t row = 0; row < self[TILES_DEEP]; row++) {
        in<uint32_t *>(self, ROWS + 4)[row] = 0;
        in<uint32_t *>(self, ROWS)[row] = 0;
        for (uint8_t column = 0; column < self[TILES_WIDE]; column++) {
            Tile &tile = in<Tile *>(self, TILES)[number++];
            const bool is_last = column == self[TILES_WIDE] - 1, is_last_row = row == self[TILES_DEEP] - 1;
            const uint8_t its_wide = wides[is_last], its_deep = deeps[is_last_row];
            tile.left = column * EACH, tile.top = row * EACH;
            tile.right = tile.left + its_wide - 1, tile.bottom = tile.top + its_deep - 1;
            tile.unknown4 = tile.unknown8 = 0;
            const uint32_t corners = its_wide * its_deep * 4, indices = its_wide * its_deep * 6;
            void *const order = orders[is_last + is_last_row * 2];
            const auto shape = [&](uint32_t with) {
                void *const its = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(corners, with, 1);
                return its;
            };
            const auto shown = [&](void *&to, void *its) {
                to = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, its, order, indices, 0, 0, 0, 0, 0, 0);
                card_dropped(its);
            };
            shown(tile.shown, shape(form));
            shown(tile.first_dark, shape(PLACES_ONLY));
            tile.first_many = 0;
            tile.first_places = room_for_many(corners * 8);
            shown(tile.second_dark, shape(PLACES_ONLY));
            tile.second_many = 0;
            tile.second_places = room_for_many(corners * 8);
            tile.shades = cleared(in(self, SHADES) * 4);
            tile.marks = cleared(in(self, MARKS) * 4);
            tile.is_dark = cleared(corners);
        }
    }
    for (void *const order : orders) card_dropped(order);
    const auto squares = [self] { return (uint32_t)(self[ALONG] * self[ACROSS]); };
    in<void *>(self, 0x54) = cleared(squares() * in(self, SHADES) * 4);
    in<void *>(self, 0x58) = room_for_many(in(self, SHADES) << 4);
    const uint32_t places = squares() * 4;
    Spot *const all = (Spot *)room_for_many(places * sizeof(Spot));
    if (all)
        for (uint32_t i = 0; i < places; i++) all[i].none = NO_NUMBER;
    in<void *>(self, 0x5c) = all;
    return self;
}

// ---- 0x8e44a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact above(float v) {   // the whole number at or above
    Exact near_it = v;
    __asm__("frndint" : "+t"(near_it));
    return (Exact)v <= near_it ? near_it : near_it + 1.0f;
}
void __fastcall heights_changed(uint8_t *self) {   // as they were asked for, with what it costs; what is about them is told
    g_repeats_zzzzzzu++;
    enum : uint32_t { SQUARES = 0x24, FREE = 0x10f0ab4, LEANS = 0x10f0af4, TOLD = 0xc, HOW = 0x23 };
    enum : int32_t { AS_IT_IS = 0x7fff, COSTS_EACH = 25 };
    struct Kept { float heights[4]; Node link; };
    struct Square { float heights[4]; uint32_t unknown; Kept *own; };
    struct Asked { int16_t was, to; uint8_t was_leaning, leaning; };
    struct Change { uint32_t unknown; int32_t left, right, top, bottom; Asked *all; uint32_t unknown18; int32_t costs; uint32_t unknown20[2]; float by; } &change = *(Change *)self;
    static_assert(sizeof(Square) == 0x18 && sizeof(Asked) == 6 && offsetof(Change, by) == 0x28);
    uint8_t *const grid = grid_known();
    const auto square = [grid](int32_t x, int32_t z) -> Square & { return in<Square *>(grid, SQUARES)[grid[ACROSS] * (uint8_t)z + x]; };
    const auto asked = [&](int32_t x, int32_t z) -> Asked & { return change.all[(change.right - change.left + 1) * (z - change.top) - change.left + x]; };
    const auto its_own_no_more = [&](int32_t x, int32_t z) {   // (it is as what it kept)
        Square &its = square(x, z);
        Kept *const own = its.own;
        if (!own) return;
        memcpy(its.heights, own->heights, sizeof its.heights);
        linked_after(at<Node *>(FREE), &own->link);
        its.own = nullptr;
    };
    change.by = 0;
    if (change.left <= change.right && change.top <= change.bottom) {
        const auto each = [&](auto f) {
            for (int32_t x = change.left; x <= change.right; x++)
                for (int32_t z = change.top; z <= change.bottom; z++) f(x, z, asked(x, z));
        };
        each([&](int32_t x, int32_t z, const Asked &its) { if (its.to == AS_IT_IS) its_own_no_more(x, z); });
        if (change.top > 0)
            for (int32_t x = lesser(grid[ACROSS] - 1, change.right + 1); x >= change.left; x--) its_own_no_more(x, change.top - 1);
        if (change.left > 0)
            for (int32_t z = at_least_none(change.top - 1); z <= change.bottom; z++) its_own_no_more(change.left - 1, z);
        if (change.bottom < grid[ALONG] - 1)
            for (int32_t x = at_least_none(change.left - 1); x <= change.right; x++) its_own_no_more(x, change.bottom + 1);
        if (change.right < grid[ACROSS] - 1)
            for (int32_t z = lesser(grid[ALONG] - 1, change.bottom + 1); z >= change.top; z--) its_own_no_more(change.right + 1, z);
        int32_t left = change.right + 1, right = change.left - 1, top = change.bottom + 1, bottom = change.top - 1;   // (none yet)
        each([&](int32_t x, int32_t z, const Asked &its) {
            if (its.to == AS_IT_IS) return;
            float heights[4];
            for (uint32_t i = 0; i < 4; i++) heights[i] = kept((Exact)its.to + at<float>(LEANS + (its.leaning >> i * 2 & 3) * 4));
            for (uint32_t i = 0; i < 4; i++) {
                const Square &now = square((uint8_t)x, z);
                const Exact is = now.own ? now.own->heights[i] : now.heights[i];
                change.by = kept((is > heights[i] ? is - heights[i] : heights[i] - is) + change.by);
            }
            tell(0x8e4220, self, x, z);
        });
        each([&](int32_t x, int32_t z, Asked &its) {
            if (its.to != its.was || its.leaning != its.was_leaning) {
                if (x < left) left = x;
                if (x > right) right = x;
                if (z < top) top = z;
                if (z > bottom) bottom = z;
            }
            its = {its.to, AS_IT_IS, its.leaning, 0};
        });
        if (left <= right && top <= bottom) {
            left = at_least_none(left - 2), top = at_least_none(top - 2);
            right = lesser(right + 2, grid[ACROSS] - 1), bottom = lesser(bottom + 2, grid[ALONG] - 1);
            ask(grid, TOLD, left, top, right, bottom, (uint32_t)HOW);
            ((void(__fastcall *)(uint8_t, uint8_t, int32_t, int32_t))0x8fb270)((uint8_t)left, (uint8_t)top, right, bottom);
        }
    }
    change.costs = whole(kept(above(kept((Exact)change.by * (float)COSTS_EACH))));
}

// ---- 0xbaa9f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall row_drawn_out(uint8_t *self, uint8_t *pointer) {   // from where it was begun to where the pointer is, along what is alike and has nothing beside it
    g_repeats_zzzzzzu++;
    enum : uint32_t { ITS_WINDOW = 0x11c, RIDE = 0x10, COSTS = 0x14, WAY = 0x18, X = 0x1c, Z = 0x20, MANY = 0x24, IS_BEGUN = 0x28, POINTS = 0xf8, WORTH = 0xf8, MONEY = 0x64 };
    struct Cell { int32_t is; uint32_t unknown[5]; };
    struct Map { uint8_t unknown[0x64]; int32_t wide, deep; const Cell *all; };
    if (!self[IS_BEGUN] || !in(self, RIDE) || !of<uint8_t>(0xbad4d0, in<void *>(self, RIDE))) return;
    const Map &map = *called<const Map *>(0x491140);
    Spot met;
    uint8_t x_there, z_there, side;
    if (!tell<uint8_t>(0xbaa5e0, self - ITS_WINDOW, pointer + POINTS, &x_there, &z_there, &side, &met)) return;
    const auto is_at = [&map](int32_t x, int32_t z) { return x < 0 || z < 0 || x >= map.wide || z >= map.deep ? -1 : map.all[z * map.wide + x].is; };
    const int32_t x = in<int32_t>(self, X), z = in<int32_t>(self, Z), its = is_at(x, z);
    const uint32_t way = in(self, WAY);
    if (way < 4) {
        const bool is_along_x = way & 1;
        const int32_t beside = way == 1 || way == 2 ? 1 : -1, from = is_along_x ? x : z, there = is_along_x ? x_there : z_there;
        int32_t many = in<int32_t>(self, MANY);
        const int32_t end = from + many;
        const bool is_on = there > from;
        const int32_t most = is_on ? there - from : end - there - 1;
        for (int32_t next = is_on ? end : from - 1; many <= most; many++, next += is_on ? 1 : -1) {
            if (is_along_x ? is_at(next, z) != its || is_at(next, z + beside) >= 0 : is_at(x, next) != its || is_at(x + beside, next) >= 0) break;
        }
        const int32_t begins = is_on ? from : end - many;
        tell(0xbb0d30, in<void *>(self, RIDE), way, is_along_x ? begins : x, is_along_x ? z : begins, many, 0u, 0u);
    }
    const int32_t money = in<int32_t>(called<void *>(0x436100), MONEY);
    tell(0x6c2e80, in<void *>(self, COSTS), ask<int32_t>(in<void *>(self, RIDE), WORTH) + money);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x702400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xa1, 0xa8, 0x29, 0x34, 0x01};
REWRITE("RepeatsZZZZZZU::LandDealtIn", 0x702400, first_0x702400, (&land_dealt_in), &g_repeats_zzzzzzu);
static const uint8_t first_0x781da0[] = {0x6a, 0xff, 0x68, 0x96, 0x1f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZU::GuestsMade", 0x781da0, first_0x781da0, (&guests_made), &g_repeats_zzzzzzu);
static const uint8_t first_0x97bce0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x58, 0x53, 0x55, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZU::ShadowsDrawn", 0x97bce0, first_0x97bce0, (&shadows_drawn), &g_repeats_zzzzzzu);
static const uint8_t first_0xce36a0[] = {0x6a, 0xff, 0x68, 0x7c, 0x74, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZU::CutAt", 0xce36a0, first_0xce36a0, (&cut_at), &g_repeats_zzzzzzu);
static const uint8_t first_0x8c7030[] = {0x6a, 0xff, 0x68, 0xf8, 0x61, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZU::LandShadowMade", 0x8c7030, first_0x8c7030, (&land_shadow_made), &g_repeats_zzzzzzu);
static const uint8_t first_0x8e44a0[] = {0x83, 0xec, 0x30, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xe3, 0x5b, 0xb2, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZU::HeightsChanged", 0x8e44a0, first_0x8e44a0, (&heights_changed), &g_repeats_zzzzzzu);
static const uint8_t first_0xbaa9f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZU::RowDrawnOut", 0xbaa9f0, first_0xbaa9f0, (&row_drawn_out), &g_repeats_zzzzzzu);
