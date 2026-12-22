// Functions the game has in two to six nearly equal versions, each written once here with what differs as its parameters:
// texts by an object's state, references handed to an object, objects found in a cache or made, grids made larger, what a ray
// meets in a tree of boxes, running costs, what two shapes have in common, vertex layouts, the edges of a grid of squares, the
// lights of a station, track pieces joined, matrices multiplied.
#include "exact_math.h"
#include "game_text.h"
#include "in_place_call.h"
#include "interfaces.h"
#include <string.h>

namespace {

volatile long g_near_twins;

// ---- texts ----------------------------------------------------------------------------------------------------------------
const char *const NO_TEXT = (const char *)0xf264ad;
// what a thing is called by its state, 0 or 1; nothing when it has no part to ask or is in another state
template <uint32_t REF, uint32_t ID, uint32_t STATE, uint32_t FIRST, uint32_t SECOND> TextBlock **__thiscall state_text(uint8_t *self, TextBlock **to) {
    g_near_twins++;
    const uint32_t name = !kept_part<ID>(self + REF) ? 0 : field(self, STATE) == 0 ? FIRST : field(self, STATE) == 1 ? SECOND : 0;
    *to = name ? wide_or_none(*(const uint16_t **)name) : wide_text(NO_TEXT);
    return to;
}
// a text another object gives, or an empty one when there is no such object
TextBlock **shared_with(TextBlock **to, TextBlock *const *from) {
    *to = *from;
    (*to)->holders++;
    return to;
}
template <uint32_t OTHER, uint32_t CALL> TextBlock **__thiscall others_text(uint8_t *self, TextBlock **to, uint32_t what) {
    g_near_twins++;
    Text made;
    TextBlock **from = &made.block;
    if (void *const other = field<void *>(self, OTHER)) from = tell<TextBlock **>(CALL, other, &made.block, what);
    else made.block = made_by(0xbcfb10, NO_TEXT);
    return shared_with(to, from);
}
template <uint32_t CALL> TextBlock **__thiscall others_wide_text(uint8_t *self, TextBlock **to) {
    g_near_twins++;
    Text made;
    TextBlock **from = &made.block;
    if (void *const other = field<void *>(self, 0x700)) from = ((TextBlock * *(__fastcall *)(TextBlock **, void *)) CALL)(&made.block, other);
    else made.block = wide_text(NO_TEXT);
    return shared_with(to, from);
}

// ---- one number asked for with an object made to gather it ----------------------------------------------------------------
template <uint32_t REF> float gathered(uint8_t *self, uint32_t what, float first, float times) {
    g_near_twins++;
    uint32_t gatherer[0x12];
    tell(0xac6ed0, gatherer, 0u, 0u, 0u, first);
    tell(0xad7b80, kept_part<0x13ce450>(self + REF), what, (uint32_t *)gatherer);
    const float result = times == 1.0f ? *(float *)&gatherer[0x10] : kept((Exact) * (float *)&gatherer[0x10] * times);
    gatherer[0] = 0xf7fc60, gatherer[1] = 0xf7fc5c;
    tell(0x800940, gatherer);
    return result;
}
template <uint32_t REF> float __thiscall gathered_from_one(uint8_t *self, uint32_t what) { return gathered<REF>(self, what, 1.0005f, 1.0f); }
template <uint32_t REF> float __thiscall gathered_part(uint8_t *self, uint32_t what) { return gathered<REF>(self, what, 0.0f, 0.08f); }
template <uint32_t REF> float __thiscall gathered_all(uint8_t *self, uint32_t what) { return gathered<REF>(self, what, 0.0f, 1.0f); }

// ---- windows' models: a list of their own and a part 0x20 into them, kept by a maker (the class's own when none is given) -----
struct ModelTables { uint32_t whole, list, part, maker; };
void *model_made(uint8_t *self, uint8_t *maker, const ModelTables &tables) {
    field(self, 0) = 0xf2694c;
    field(self, 4) = 0xf3a07c;
    // an empty list {first, its end, a node with no next, the list again}
    uint32_t *const list = &field(self, 8);
    list[0] = (uint32_t)(uintptr_t)&list[3], list[1] = 0, list[2] = 0, list[3] = 0, list[4] = (uint32_t)(uintptr_t)list, list[5] = 0;
    tell(0x6af6c0, self + 0x20, self);
    field(self, 0) = tables.whole, field(self, 4) = tables.list, field(self, 0x20) = tables.part;
    return maker;
}
void model_kept(uint8_t *maker, const ModelTables &tables) {
    const bool own = !maker;
    if (own) maker = *(uint8_t **)tables.maker;
    if (!maker[4]) {
        uint32_t kind[5];
        tell(0xbecc10, maker, tell(0xbeca40, kind, 0x1305d04u, 0x20u));
        tell(0xbec5e0, kind);
    }
    if (own) (*(uint8_t **)tables.maker)[4] = 1;
}
template <uint32_t WHOLE, uint32_t LIST, uint32_t PART, uint32_t MAKER, uint32_t GIVEN> void *__thiscall model_of(uint8_t *self, uint8_t *maker, uint32_t what) {
    g_near_twins++;
    const ModelTables tables = {WHOLE, LIST, PART, MAKER};
    model_made(self, maker, tables);
    field(self, 0x40) = 0, field(self, 0x44) = 0, field(self, 0x48) = 0;
    field(self, GIVEN) = what;
    model_kept(maker, tables);
    return self;
}
void *__thiscall small_model(uint8_t *self, uint8_t *maker) {
    g_near_twins++;
    const ModelTables tables = {0xf48e7c, 0xf48e68, 0xf48e3c, 0x12f7e84};
    model_made(self, maker, tables);
    field(self, 0x40) = 0, field(self, 0x44) = 0;
    model_kept(maker, tables);
    return self;
}

// ---- references handed to an object ---------------------------------------------------------------------------------------
// made for the moment, of the kind the member keeps, to `object`; let go after the member's own function took it
void handed(uint8_t *member, uint32_t assign, void *object, uint32_t kind) {
    uint32_t reference[7];
    in_place::reference_to(reference, object);
    reference[0] = kind, reference[5] = (uint32_t)(uintptr_t)object, ((uint8_t *)reference)[0x18] = 1;
    tell(assign, member, (uint32_t *)reference);
    tell(0x40f730, reference);
}
void made_ready(uint8_t *self) {
    if (!(self[0x2c] & 1)) tell(0x800860, self);
}
void __thiscall given_and_shown(uint8_t *self, void *object, uint8_t show) {
    g_near_twins++;
    handed(self + 0x80, 0xb87210, object, 0xf9c1b8);
    made_ready(self);
    if (show) tell(0xb8f570, self);
}
uint32_t __thiscall given_and_asked(uint8_t *self, void *object) {
    g_near_twins++;
    handed(self + 0xe8, 0x4aa760, object, 0xf30b38);
    made_ready(self);
    return ask(self, 0x28);
}
void __thiscall given_and_cleared(uint8_t *self, void *object) {
    g_near_twins++;
    handed(self + 0x50, 0x4b52d0, object, 0xf2cd3c);
    tell(0x59dc60, self, 0u);
    made_ready(self);
}
void __thiscall given_in_place(uint8_t *self, void *object) {
    g_near_twins++;
    handed(self + 0xb0, 0xb956f0, object, 0xf9c950);
    if (field<int32_t>(self, 0xac) >= 0) tell(0xba2db0, self, field(self, 0xac), object);
}
void __thiscall given_ready(uint8_t *self, void *object) {
    g_near_twins++;
    handed(self + 0x80, 0x4e6410, object, 0xf35618);
    made_ready(self);
}
// a piece of track joined to its neighbours: each neighbour's side towards the other set (the two versions are each other's mirror)
template <uint32_t NEXT, uint32_t BEFORE, uint32_t A, uint32_t B, uint32_t C, uint32_t D> void __thiscall piece_joined(uint8_t *self, uint8_t *piece, uint8_t both, uint8_t round) {
    g_near_twins++;
    auto hand = [](uint8_t *member, void *object) { handed(member, 0x4e6410, object, 0xf35618); };
    tell(0x5c45e0, piece, self);
    if (tell(NEXT, self)) {
        hand(tell<uint8_t *>(NEXT, self) + A, piece);
        hand(piece + B, tell<void *>(NEXT, self));
    }
    if (!tell(BEFORE, self)) hand(self + C, piece);
    hand(self + D, piece);
    if (both && round) {
        hand(piece + A, tell<void *>(BEFORE, self));
        hand(tell<uint8_t *>(BEFORE, self) + B, piece);
    }
}
// the two lights of a station, made the first time it is open; each member keeps a reference {its class, handle, link}
void light_kept(uint8_t *member, uint32_t name, uint32_t on) {
    void *const light = tell<void *>(0x9c5d50, singleton(0x9c5560), name);
    tell(0x9d4e40, light, on);
    uint32_t reference[5];
    in_place::reference_to(reference, light);
    Node *const link = (Node *)(member + 8);
    unlink(link);
    tell(0x8055c0, field<void *>(member, 4), 0u);
    uint8_t *const handle = (uint8_t *)(uintptr_t)reference[1];
    ++field(handle, 8);
    field<void *>(member, 4) = handle;
    Node *const head = field<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    ask(member, 0);
    tell(0x40f730, reference);
}
template <uint32_t FIRST, uint32_t SECOND, uint32_t SECOND_ON, uint32_t DONE> void __thiscall lights_made(uint8_t *self) {
    g_near_twins++;
    if (!(self[0x40] & 1)) return;
    if (!*(uint32_t *)0x12f523c)
        if (void *const all = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0xf0)) tell(0x54bc30, all, 0u, 0u, 0u);
    if (!has_object(self + 0x4c)) light_kept(self + 0x48, FIRST, 1);
    if (!has_object(self + 0x60)) light_kept(self + 0x5c, SECOND, SECOND_ON);
    field(self, 0x40) |= DONE;
}

// ---- things found in a cache, the last used first, or made ----------------------------------------------------------------
// an entry: {its class, +4 link, +0x10 whose it is, +0x14 the words it is known by, after them what was made (0 when it could not be)}
void put_first(Node *node, void *list) {
    Node *const head = *(Node **)list;
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}
template <uint32_t WORDS, uint32_t CLASS, uint32_t MAKE, class Same> uint32_t *found_or_made(uint8_t *self, const uint32_t *key, uint32_t list, uint32_t other_list, Same same) {
    g_near_twins++;
    for (Node *node = field<Node *>(self, list + 8); node && node->next; node = node->next)
        if (same((const uint32_t *)node->value + 5)) {
            unlink(node);
            put_first(node, self + list);
            return (uint32_t *)node->value;
        }
    uint32_t *made = (uint32_t *)((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x18 + WORDS * 4);
    if (made) {
        made[0] = CLASS;
        made[3] = (uint32_t)(uintptr_t)made;
        made[4] = (uint32_t)(uintptr_t)self;
        for (uint32_t i = 0; i < WORDS; i++) made[5 + i] = key[i];
        made[5 + WORDS] = 0;
        tell(MAKE, made);
    }
    if (!*(volatile uint32_t *)&made[5 + WORDS]) {
        ask(made, 0, 1u);
        return nullptr;
    }
    put_first((Node *)&made[1], self + ((key[WORDS - 2] & 5) || !other_list ? list : other_list));
    return made;
}
uint32_t *__thiscall texture_found(uint8_t *self, const uint32_t *key) {
    return found_or_made<5, 0xfb758c, 0xc5be30>(self, key, 0x44, 0x74, [key](const uint32_t *k) { return !memcmp(k, key, 20); });
}
uint32_t *__thiscall buffer_found(uint8_t *self, const uint32_t *key) {
    return found_or_made<4, 0xfb7590, 0xc5bfd0>(self, key, 0x8c, 0xbc, [key](const uint32_t *k) { return !memcmp(k, key, 16); });
}
uint32_t *__thiscall surface_found(uint8_t *self, const uint32_t *key) {   // (one that can do more than is asked will do)
    return found_or_made<5, 0xfb7588, 0xc5bd50>(self, key, 0x14, 0, [key](const uint32_t *k) {
        return !memcmp(k, key, 12) && ((uint8_t)key[3] || !(uint8_t)k[3]) && k[4] == key[4];
    });
}

// ---- a grid of cells made larger ------------------------------------------------------------------------------------------
struct Cell { uint32_t word0, object, word8, owner, word10, kind; };   // two to each place of the grid
struct Grid { uint8_t before[0x58], width, height, pad[2]; Cell *cells; uint32_t owner; };
enum Grown { COLUMNS_BEFORE, COLUMNS_AFTER, ROWS_AFTER };
template <Grown HOW> bool __thiscall grid_grown(Grid *grid, int32_t by) {
    g_near_twins++;
    uint8_t &side = HOW == ROWS_AFTER ? grid->height : grid->width;
    if (by <= 0 || side + by > 0xfe) return false;
    const uint8_t larger = (uint8_t)(side + by);
    Cell *const cells = ((Cell * (__fastcall *)(uint8_t, uint8_t)) 0x93d870)(HOW == ROWS_AFTER ? grid->width : larger, HOW == ROWS_AFTER ? larger : grid->height);
    for (uint8_t y = 0; y < grid->height; y++)
        for (uint8_t x = 0; x < grid->width; x++)
            for (uint32_t layer = 0; layer < 2; layer++) {
                Cell &from = grid->cells[(y * grid->width + x) * 2 + layer];
                Cell &to = cells[(y * (HOW == ROWS_AFTER ? grid->width : grid->width + by) + x + (HOW == COLUMNS_BEFORE ? by : 0)) * 2 + layer];
                to.kind = from.kind;
                if (from.object) {
                    tell(0x93cd30, &to, from.object);
                    tell(0x93cbe0, &from);
                }
                to.owner = grid->owner;
            }
    if (grid->cells) {   // (made with new[], how many in front of them)
        uint32_t *const block = (uint32_t *)grid->cells - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(grid->cells, sizeof(Cell), block[0], 0x93cd20);
        ((void(__cdecl *)(void *))0xbce010)(block);
    }
    grid->cells = cells;
    side = (uint8_t)(side + by);
    tell(0x93d990, grid);
    tell(0x94ad30, grid);
    return true;
}

// ---- the nearest thing a ray meets in a tree of boxes ---------------------------------------------------------------------
struct Box { float low[3], high[3]; void *object; uint32_t used; };
struct Branch { uint32_t children; float low, high; uint32_t any; int32_t count; uint32_t word14; Box *boxes; };   // (its children by bits 0-3)
struct Hit { uint32_t words[8], kinds, object; float distance; };   // (+0x10 the ray itself, +0x20 the kinds it can meet)
struct Ray { uint32_t from, to; Hit *hit; };
bool crosses(const Ray *ray, const float *low, const float *high) {
    float at;
    return ((uint8_t(__fastcall *)(uint32_t, uint32_t, const float *, const float *, float *))0xcda7f0)(ray->from, ray->to, low, high, &at) != 0;
}
struct ByKind {
    static bool meets(uint8_t *object, Hit *hit, float *distance) {
        return (hit->kinds & field(object, 0x2ac)) && tell<uint8_t>(0x7c24b0, object, hit, &hit->words[4], distance);
    }
};
struct ByPart {
    static bool meets(uint8_t *object, Hit *hit, float *distance) {
        return tell<uint8_t>(0xb81f20, inside(tell<uint8_t *>(0xb44910, object), 0x40), hit, &hit->words[4], distance) != 0;
    }
};
struct ByItself {
    static bool meets(uint8_t *object, Hit *hit, float *distance) { return tell<uint8_t>(0xb56510, object, hit, &hit->words[4], distance) != 0; }
};
template <class HOW, uint32_t ITSELF> void __thiscall branch_met(uint8_t *self, const Ray *ray, int32_t index, const float *corner, const float *size) {
    g_near_twins++;
    Branch *const branches = field<Branch *>(self, 8);
    const Branch &branch = branches[index];
    for (int32_t i = 0; i < branch.count; i++) {
        const Box &box = branch.boxes[i];
        if (!box.used || !crosses(ray, box.low, box.high)) continue;
        Hit *const hit = ray->hit;
        float distance;
        if (!HOW::meets((uint8_t *)box.object, hit, &distance) || (hit->object && !(distance < hit->distance))) continue;
        hit->object = (uint32_t)(uintptr_t)box.object;
        *(uint32_t *)&hit->distance = *(uint32_t *)&distance;
    }
    // the four quarters, each looked into a quarter of its own size beyond its edges
    if (!(branch.children & 0xf)) return;
    for (int32_t i = 0; i < 4; i++) {
        if (!(branch.children & (1u << i))) continue;
        const float half[2] = {kept((Exact)size[0] * 0.5f), kept((Exact)size[1] * 0.5f)};
        const Exact x = (Exact)(i & 1 ? 0.75f : 0.25f) * half[0] + corner[0];
        const float to[2] = {kept(x), kept((Exact)(i & 2 ? 0.75f : 0.25f) * half[1] + corner[1])};
        const Branch &child = field<Branch *>(self, 8)[index * 4 + 1 + i];
        const float low[4] = {to[0], child.low, to[1], 0}, high[4] = {kept(x + half[0]), child.high, kept((Exact)to[1] + half[1]), 0};
        if (crosses(ray, low, high)) tell(ITSELF, self, ray, index * 4 + 1 + i, (const float *)to, (const float *)half);
    }
}

// ---- what a thing costs to run --------------------------------------------------------------------------------------------
// by its kind's prices: V holds where those are, which differ between the two versions
template <class V> int32_t __thiscall running_cost(uint8_t *self, uint8_t all) {
    g_near_twins++;
    const uint32_t mode = field(self, 0x120);
    auto price = [self](uint32_t at) { return field<int32_t>(field<void *>(kept_part<0x13ce3f8>(self + 0x180), 0xc0), at); };
    int32_t cost = 0;
    if (mode == 0) cost = price(V::EACH) * field<int32_t>(self, 0x138) + price(V::BASE);
    else if (mode <= 4) {
        cost = price(V::EACH + 0x10) * field<int32_t>(self, 0x138) + price(V::BASE + 0x10);
        if (mode == 4) cost += price(V::EXTRA);
        if (mode == 2) cost += price(V::EXTRA + 8) * field<int32_t>(self, 0x124);
        if (mode == 3) cost += price(V::EXTRA + 0x10) * (field<int32_t>(self, 0x124) / 3) * 3;
    } else if (mode <= 9) cost = price(V::OTHER);
    if (!all) return cost;
    each_value(field<Node *>(self, 0x1c4), [&cost](uint8_t *thing) {
        cost += ask<int32_t>(tell<uint8_t *>(0x8277a0, tell<void *>(0x833850, thing)) + 0x40, V::THING_COST);
    });
    for (uint32_t i = 0; i < 4; i++)
        if (uint8_t *const part = kept_part<0x13cde74>(self + 0x218 + i * 0x1c)) cost += ask<int32_t>(part, V::PART_COST);
    return cost;
}
struct PricesNow { enum { EACH = 0x184, BASE = 0x180, EXTRA = 0x1a4, OTHER = 0x19c, THING_COST = 4, PART_COST = 0xf0 }; };
struct PricesThen { enum { EACH = 0x17c, BASE = 0x178, EXTRA = 0x1a0, OTHER = 0x198, THING_COST = 0, PART_COST = 0xf8 }; };

// ---- two shapes compared --------------------------------------------------------------------------------------------------
// each pair of the six kinds (what their slot 0x30 says) has a function of its own, which wants them in this order of kinds: 3, 0, 1, 2, 4, 5.
// Given the other way round, the shapes change places and so does which of them is asked about (bit 0 of `side`).
uint32_t pair_compared(uint8_t *self, uint8_t *a, uint8_t *b, uint32_t side, uint32_t kind_a, uint32_t kind_b) {
    static const uint8_t place[6] = {1, 2, 3, 0, 4, 5};
    static const uint32_t of[6][6] = {
        {0x71cfa0, 0x71ea30, 0x71ea70, 0x71eae0, 0x71eb50, 0x71ebc0}, {0, 0, 0x71d0a0, 0x71d0f0, 0x71d140, 0x71d190},
        {0, 0, 0x71d1e0, 0x71d250, 0x71d520, 0x71d590},               {0, 0, 0, 0x71d2c0, 0x71d670, 0x71d600},
        {0, 0, 0, 0, 0x71d330, 0x71d3d0},                             {0, 0, 0, 0, 0, 0x71d480}};
    if (kind_a == 0 && kind_b == 0) return field(a, 0xa4) == field(b, 0xa4);
    if (place[kind_a] > place[kind_b]) {
        uint8_t *const c = a;
        const uint32_t k = kind_a;
        a = b, b = c, kind_a = kind_b, kind_b = k, side ^= 1;
    }
    const uint32_t function = of[place[kind_a]][place[kind_b]];
    if (place[kind_a] >= 4) return tell(function, self, a, b, side, 1u);
    return tell(function, self, a, b, side);
}
bool has_side(uint8_t *shape, uint8_t side) { return shape[0xd0] == side || shape[0xd1] == side; }
uint32_t __thiscall shapes_compared(uint8_t *self, uint8_t *a, uint8_t *b, uint32_t side, uint8_t check) {
    g_near_twins++;
    if (check && !(has_side(a, (uint8_t)side) && has_side(b, (uint8_t)side ^ 1))) return 0;
    const uint32_t kind_a = ask(a, 0x30);
    if (kind_a > 5) return 0;
    const uint32_t kind_b = ask(b, 0x30);
    return kind_b > 5 ? 0 : pair_compared(self, a, b, side, kind_a, kind_b);
}
uint32_t __thiscall shapes_compared_but_third(uint8_t *self, uint8_t *a, uint8_t *b, uint32_t side, uint8_t check) {   // (the first is never of kind 3)
    g_near_twins++;
    if (check && !has_side(b, (uint8_t)side ^ 1)) return 0;
    const uint32_t kind_a = ask(a, 0x30);
    if (kind_a > 5 || kind_a == 3) return 0;
    const uint32_t kind_b = ask(b, 0x30);
    return kind_b > 5 ? 0 : pair_compared(self, a, b, side, kind_a, kind_b);
}

// ---- vertex layouts -------------------------------------------------------------------------------------------------------
struct VertexPart { uint8_t type, use, index, zero; };
struct VertexLayout {
    VertexPart parts[32];
    int32_t count;
    void add(uint8_t type, uint8_t use, uint8_t index) { parts[count++] = {type, use, index, 0}; }
    explicit VertexLayout(uint32_t format) : count(0) {   // from Direct3D's old way of saying it, bits
        if ((format & 3) == 1) add(2, 0, 0);              // a place, or one on the screen
        if ((format & 3) == 2) add(3, 9, 0);
        if (format & 4) add(2, 3, 0);
        if (format & 8) add(2, 6, 1);
        if ((format & 0x30) == 0x10) add(2, 6, 0);
        if ((format & 0x30) == 0x20) add(3, 6, 0);
        const uint32_t blend = format & 0x1c0;
        if (blend == 0x40 || blend == 0xc0 || blend == 0x100) add(4, 2, 0);
        if (blend == 0x80 || blend == 0x100) add(4, 1, 0);
        if (format & 0x200) add(4, 10, 0);
        if (format & 0x400) add(4, 10, 1);
        for (uint32_t i = 0; i < ((format >> 12) & 0xf); i++) add(1, 5, (uint8_t)i);
        if (format & 0x10000) add(0, 4, 0);
        if (format & 0x20000) add(0, 4, 1);
    }
};
struct KnownLayout { uint32_t words[2]; uint16_t count, pad; const VertexPart *parts; };
struct Layouts {
    void *table;
    uint32_t count, words[2];
    KnownLayout **known;
    uint32_t more[4], by_format;
    uint32_t *number_of(uint32_t *to, uint32_t format) {   // the number of the layout a format is, made if there is none like it
        if (const uint16_t *const seen = tell<const uint16_t *>(0xbd65d0, &by_format, &format)) {
            *to = *seen;
            return to;
        }
        const VertexLayout layout(format);
        uint32_t i = 0;
        while (i < count && !(known[i]->count == layout.count && !memcmp(known[i]->parts, layout.parts, layout.count * sizeof(VertexPart)))) i++;
        if (i >= count) {
            KnownLayout *const made = ask<KnownLayout *>(this, 0, (const VertexPart *)layout.parts, layout.count);
            tell(0xbd7580, &count, count + 1);
            known[count] = made;
            i = count++;
        }
        uint32_t number = i;
        tell(0xbd6540, &by_format, &format, &number);
        *to = i;
        return to;
    }
};
uint32_t *__thiscall layout_number(Layouts *self, uint32_t *to, uint32_t format) {
    g_near_twins++;
    return self->number_of(to, format);
}
uint32_t *__fastcall layout_number_shared(uint32_t *to, uint32_t format) {
    g_near_twins++;
    return (*(Layouts **)0x13d0db0)->number_of(to, format);
}

// ---- the edges of a grid of squares ---------------------------------------------------------------------------------------
struct EdgeSquare { int32_t x, y; uint16_t side, kind; uint32_t material; };
struct Material { uint32_t words[2]; uint16_t kind; uint8_t flags, pad; uint32_t value; };
// (the squares both of whose flags are set, or all the others)
template <bool BOTH> int32_t __thiscall edge_squares(uint8_t *self, EdgeSquare *to) {   // round from the top left; how many
    g_near_twins++;
    uint8_t *const world = singleton<uint8_t *>(0x40a090);
    made_ready(world);
    const int32_t width = field<uint8_t *>(world, 0x54)[4], height = field<uint8_t *>(world, 0x54)[5];
    int32_t count = 0, corner = 0;
    auto add = [&](int32_t x, int32_t y, uint16_t side) {
        const uint16_t triangle = tell<uint16_t>(0x95a570, self, corner, corner + 1);
        corner += 2;
        const Material &m = field<Material *>(self, 0x14)[*(uint16_t *)(field<uint8_t *>(self, 8) + triangle * 16 + 4)];
        if (((m.flags & 1) && (m.flags & 6)) != BOTH) return;
        to[count++] = {x, y, side, m.kind, m.value};
    };
    for (int32_t x = 0; x < width; x++) add(x, 0, 2);
    for (int32_t y = 0; y < height; y++) add(width - 1, y, 1);
    for (int32_t x = width - 1; x >= 0; x--) add(x, height - 1, 3);
    for (int32_t y = height - 1; y >= 0; y--) add(0, y, 0);
    return count;
}

// ---- matrices multiplied --------------------------------------------------------------------------------------------------
// the order each number's four products are added up in, which decides its last bit
const uint8_t SUM_ORDER[4][4][4] = {{{3, 0, 2, 1}, {2, 1, 0, 3}, {1, 0, 3, 2}, {1, 3, 0, 2}},
                                    {{0, 1, 3, 2}, {3, 2, 1, 0}, {3, 2, 0, 1}, {0, 3, 2, 1}},
                                    {{0, 1, 3, 2}, {3, 2, 1, 0}, {3, 2, 0, 1}, {0, 3, 2, 1}},
                                    {{0, 1, 3, 2}, {3, 2, 1, 0}, {3, 0, 2, 1}, {0, 3, 2, 1}}};
template <uint32_t ROWS, uint32_t STRIDE> float *__thiscall placed_matrix(uint8_t *self, float *to, int32_t which) {   // one of its own, by where it is
    g_near_twins++;
    const float *const where = (const float *)(tell<uint8_t *>(0x833850, self) + 0xf0);
    const float *const own = (const float *)(field<uint8_t *>(self, ROWS) + which * STRIDE);
    float made[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            const uint8_t *const k = SUM_ORDER[i][j];
            Exact sum = (Exact)own[i * 4 + k[0]] * where[k[0] * 4 + j];
            for (int n = 1; n < 4; n++) sum += (Exact)own[i * 4 + k[n]] * where[k[n] * 4 + j];
            made[i * 4 + j] = kept(sum);
        }
    memcpy(to, made, sizeof made);
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4b63c0[] = {0x6a, 0xff, 0x68, 0x7c, 0x1c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::StateText4B63C0", 0x4b63c0, first_0x4b63c0, (&state_text<0x3c, 0x12f5544, 0x22c, 0x1304ed8, 0x12fb858>), &g_near_twins);
static const uint8_t first_0x4df520[] = {0x6a, 0xff, 0x68, 0x7c, 0x5a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::StateText4DF520", 0x4df520, first_0x4df520, (&state_text<0x38, 0x12f4b54, 0x250, 0x1301208, 0x12fb858>), &g_near_twins);
static const uint8_t first_0x7af8a0[] = {0x6a, 0xff, 0x68, 0x3c, 0x6b, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::StateText7AF8A0", 0x7af8a0, first_0x7af8a0, (&state_text<0x38, 0x1309020, 0x208, 0x12fb858, 0x1301208>), &g_near_twins);
static const uint8_t first_0xcaf5d0[] = {0x6a, 0xff, 0x68, 0x1d, 0x5c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::OthersTextCAF5D0", 0xcaf5d0, first_0xcaf5d0, (&others_text<0x5c, 0xc3c790>), &g_near_twins);
static const uint8_t first_0xcafc70[] = {0x6a, 0xff, 0x68, 0x0d, 0x5d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::OthersTextCAFC70", 0xcafc70, first_0xcafc70, (&others_text<0x34, 0xcaf5d0>), &g_near_twins);
static const uint8_t first_0x5a78d0[] = {0x6a, 0xff, 0x68, 0xcd, 0x2e, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::OthersWideText5A78D0", 0x5a78d0, first_0x5a78d0, (&others_wide_text<0x5a7380>), &g_near_twins);
static const uint8_t first_0x5a79e0[] = {0x6a, 0xff, 0x68, 0x1d, 0x2f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::OthersWideText5A79E0", 0x5a79e0, first_0x5a79e0, (&others_wide_text<0x5a7740>), &g_near_twins);
static const uint8_t first_0xad89c0[] = {0x6a, 0xff, 0x68, 0xa8, 0xb2, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GatheredFromOne", 0xad89c0, first_0xad89c0, (&gathered_from_one<0x98>), &g_near_twins);
static const uint8_t first_0xad88e0[] = {0x6a, 0xff, 0x68, 0x88, 0xb2, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GatheredAllAD88E0", 0xad88e0, first_0xad88e0, (&gathered_all<0xb4>), &g_near_twins);
static const uint8_t first_0xaf49c0[] = {0x6a, 0xff, 0x68, 0x48, 0xde, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GatheredAllAF49C0", 0xaf49c0, first_0xaf49c0, (&gathered_all<0xa0>), &g_near_twins);
static const uint8_t first_0xaf48f0[] = {0x6a, 0xff, 0x68, 0x28, 0xde, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GatheredPart", 0xaf48f0, first_0xaf48f0, (&gathered_part<0x68>), &g_near_twins);
static const uint8_t first_0xad8810[] = {0x6a, 0xff, 0x68, 0x68, 0xb2, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GatheredAllAD8810", 0xad8810, first_0xad8810, (&gathered_all<0x60>), &g_near_twins);
static const uint8_t first_0xaf4820[] = {0x6a, 0xff, 0x68, 0x08, 0xde, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GatheredAllAF4820", 0xaf4820, first_0xaf4820, (&gathered_all<0x4c>), &g_near_twins);
static const uint8_t first_0x63c840[] = {0x6a, 0xff, 0x68, 0xd6, 0x12, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::ModelOf63C840", 0x63c840, first_0x63c840, (&model_of<0xf49148, 0xf49134, 0xf49108, 0x12f7e90, 0x40>), &g_near_twins);
static const uint8_t first_0x7468b0[] = {0x6a, 0xff, 0x68, 0xc6, 0xe6, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::ModelOf7468B0", 0x7468b0, first_0x7468b0, (&model_of<0xf6b230, 0xf6b21c, 0xf6b1f0, 0x13064dc, 0x48>), &g_near_twins);
static const uint8_t first_0x86ef60[] = {0x6a, 0xff, 0x68, 0x66, 0x25, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::ModelOf86EF60", 0x86ef60, first_0x86ef60, (&model_of<0xf78500, 0xf784ec, 0xf784c0, 0x1310ebc, 0x40>), &g_near_twins);
static const uint8_t first_0x63a5b0[] = {0x6a, 0xff, 0x68, 0x66, 0x0e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::SmallModel", 0x63a5b0, first_0x63a5b0, (&small_model), &g_near_twins);
static const uint8_t first_0xb90900[] = {0x6a, 0xff, 0x68, 0x38, 0x95, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GivenAndShown", 0xb90900, first_0xb90900, (&given_and_shown), &g_near_twins);
static const uint8_t first_0xbafe30[] = {0x6a, 0xff, 0x68, 0xf8, 0xbf, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GivenAndAsked", 0xbafe30, first_0xbafe30, (&given_and_asked), &g_near_twins);
static const uint8_t first_0x59e270[] = {0x6a, 0xff, 0x68, 0xd8, 0x25, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GivenAndCleared", 0x59e270, first_0x59e270, (&given_and_cleared), &g_near_twins);
static const uint8_t first_0xba2ef0[] = {0x6a, 0xff, 0x68, 0xb8, 0xaa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GivenInPlace", 0xba2ef0, first_0xba2ef0, (&given_in_place), &g_near_twins);
static const uint8_t first_0x5f1f20[] = {0x6a, 0xff, 0x68, 0xc8, 0x68, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwins::GivenReady", 0x5f1f20, first_0x5f1f20, (&given_ready), &g_near_twins);
static const uint8_t first_0x5d89c0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x80, 0x58, 0xe2, 0x00, 0x50};
REWRITE("NearTwins::PieceJoined5D89C0", 0x5d89c0, first_0x5d89c0, (&piece_joined<0x5d5030, 0x5d4fd0, 0x158, 0x174, 0x6c, 0x88>), &g_near_twins);
static const uint8_t first_0x5d8ce0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc0, 0x58, 0xe2, 0x00, 0x50};
REWRITE("NearTwins::PieceJoined5D8CE0", 0x5d8ce0, first_0x5d8ce0, (&piece_joined<0x5d4fd0, 0x5d5030, 0x174, 0x158, 0x88, 0x6c>), &g_near_twins);
static const uint8_t first_0x54eb40[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x4b, 0xd7, 0xe1, 0x00, 0x50};
REWRITE("NearTwins::LightsMade54EB40", 0x54eb40, first_0x54eb40, (&lights_made<0x12f5250, 0x12f52ac, 0, 4>), &g_near_twins);
static const uint8_t first_0x54f1a0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xab, 0xd7, 0xe1, 0x00, 0x50};
REWRITE("NearTwins::LightsMade54F1A0", 0x54f1a0, first_0x54f1a0, (&lights_made<0x12f52c4, 0x12f52c4, 1, 2>), &g_near_twins);
static const uint8_t first_0xc5c7f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xdb, 0x26, 0xea, 0x00, 0x50};
REWRITE("NearTwins::TextureFound", 0xc5c7f0, first_0xc5c7f0, (&texture_found), &g_near_twins);
static const uint8_t first_0xc5c990[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xfb, 0x26, 0xea, 0x00, 0x50};
REWRITE("NearTwins::BufferFound", 0xc5c990, first_0xc5c990, (&buffer_found), &g_near_twins);
static const uint8_t first_0xc5c670[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xbb, 0x26, 0xea, 0x00, 0x50};
REWRITE("NearTwins::SurfaceFound", 0xc5c670, first_0xc5c670, (&surface_found), &g_near_twins);
static const uint8_t first_0x94c2f0[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x85, 0xdb, 0x57, 0x8b, 0xf9, 0x0f};
REWRITE("NearTwins::GridGrown94C2F0", 0x94c2f0, first_0x94c2f0, (&grid_grown<COLUMNS_BEFORE>), &g_near_twins);
static const uint8_t first_0x94c480[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x85, 0xdb, 0x57, 0x8b, 0xf9, 0x0f};
REWRITE("NearTwins::GridGrown94C480", 0x94c480, first_0x94c480, (&grid_grown<COLUMNS_AFTER>), &g_near_twins);
static const uint8_t first_0x94c790[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x85, 0xdb, 0x57, 0x8b, 0xf9, 0x0f};
REWRITE("NearTwins::GridGrown94C790", 0x94c790, first_0x94c790, (&grid_grown<ROWS_AFTER>), &g_near_twins);
static const uint8_t first_0x7b7530[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x45, 0x0c, 0x6b, 0xc0};
REWRITE("NearTwins::BranchMet7B7530", 0x7b7530, first_0x7b7530, (&branch_met<ByKind, 0x7b7530>), &g_near_twins);
static const uint8_t first_0xb73450[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x45, 0x0c, 0x6b, 0xc0};
REWRITE("NearTwins::BranchMetB73450", 0xb73450, first_0xb73450, (&branch_met<ByPart, 0xb73450>), &g_near_twins);
static const uint8_t first_0xb5d920[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x45, 0x0c, 0x6b, 0xc0};
REWRITE("NearTwins::BranchMetB5D920", 0xb5d920, first_0xb5d920, (&branch_met<ByItself, 0xb5d920>), &g_near_twins);
static const uint8_t first_0xab1020[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x33, 0xed, 0x83};
REWRITE("NearTwins::RunningCostAB1020", 0xab1020, first_0xab1020, (&running_cost<PricesNow>), &g_near_twins);
static const uint8_t first_0xab0c50[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x33, 0xed, 0x83};
REWRITE("NearTwins::RunningCostAB0C50", 0xab0c50, first_0xab0c50, (&running_cost<PricesThen>), &g_near_twins);
static const uint8_t first_0x7214a0[] = {0x8a, 0x44, 0x24, 0x10, 0x84, 0xc0, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x55, 0x56, 0x8b};
REWRITE("NearTwins::ShapesCompared", 0x7214a0, first_0x7214a0, (&shapes_compared), &g_near_twins);
static const uint8_t first_0x721100[] = {0x8a, 0x44, 0x24, 0x10, 0x84, 0xc0, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x55, 0x56, 0x8b};
REWRITE("NearTwins::ShapesComparedButThird", 0x721100, first_0x721100, (&shapes_compared_but_third), &g_near_twins);
static const uint8_t first_0xbd9670[] = {0x83, 0xec, 0x54, 0xa1, 0xb0, 0x0d, 0x3d, 0x01, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("NearTwins::LayoutNumberShared", 0xbd9670, first_0xbd9670, (&layout_number_shared), &g_near_twins);
static const uint8_t first_0xbd9200[] = {0x83, 0xec, 0x4c, 0x53, 0x55, 0x8b, 0xe9, 0x8d, 0x44, 0x24, 0x5c, 0x8d, 0x4d, 0x24};
REWRITE("NearTwins::LayoutNumber", 0xbd9200, first_0xbd9200, (&layout_number), &g_near_twins);
static const uint8_t first_0x95a7e0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x33, 0xed, 0x8b, 0xf9, 0x89, 0x6c, 0x24};
REWRITE("NearTwins::EdgeSquares95A7E0", 0x95a7e0, first_0x95a7e0, (&edge_squares<false>), &g_near_twins);
static const uint8_t first_0x95c260[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x33, 0xed, 0x8b, 0xf9, 0x89, 0x6c, 0x24};
REWRITE("NearTwins::EdgeSquares95C260", 0x95c260, first_0x95c260, (&edge_squares<true>), &g_near_twins);
static const uint8_t first_0x46c7c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0xe8, 0x7f};
REWRITE("NearTwins::PlacedMatrix46C7C0", 0x46c7c0, first_0x46c7c0, (&placed_matrix<0x6c, 0x50>), &g_near_twins);
static const uint8_t first_0x81cb60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0xe8, 0xdf};
REWRITE("NearTwins::PlacedMatrix81CB60", 0x81cb60, first_0x81cb60, (&placed_matrix<0x64, 0x60>), &g_near_twins);
