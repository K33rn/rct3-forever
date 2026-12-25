// Near twins once more: lights in sight, by themselves, in a list of cells and in a tree of them.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zp;

// ---- lights in sight ------------------------------------------------------------------------------------------------------------------------
struct Lamp {
    enum : uint32_t { AT_SOME_TIMES, AT_OTHERS };
    uint32_t value, rest[3];
    float at[3];
    uint32_t more;
    uint8_t what, is_always_on, no[6];
    float far_off;
    uint32_t when, comes_nearer;   // comes_nearer 1: drawn a little towards the camera
    float by;
    uint32_t last[2];
};
static_assert(sizeof(Lamp) == 0x40 && __builtin_offsetof(Lamp, far_off) == 0x28 && __builtin_offsetof(Lamp, by) == 0x34);

struct Lamps {
    Lamp *all;
    void *drawn_by;
    uint8_t is_on[2];   // by Lamp::when
    uint8_t *camera;

    // Drawn when it is on and near enough. The game adds the squares of both lengths in an order that differs from place to place.
    template <int FAR_ORDER, int LENGTH_ORDER> void draw(uint32_t which) const {
        const Lamp &it = all[which];
        if (!it.is_always_on && !(it.when == Lamp::AT_SOME_TIMES && is_on[0]) && !(it.when == Lamp::AT_OTHERS && is_on[1])) return;
        const float *const eye = &field<const float>(camera, 0x160), *const looks = &field<const float>(camera, 0x140);
        const bool is_flat = field<uint8_t>(camera, 0x1a6) != 0;
        const Exact off = is_flat ? (Exact)field<const float>(camera, 0x198) : root(squared<FAR_ORDER>((Exact)it.at[0] - eye[0], (Exact)it.at[1] - eye[1], (Exact)it.at[2] - eye[2]));
        float place[3] = {it.at[0], it.at[1], it.at[2]};
        if (it.comes_nearer == 1) {
            float x, y;
            Exact z, by;
            if (is_flat) {   // (all of them the same way, against the camera's)
                const Exact length = root((Exact)looks[0] * looks[0] + (Exact)looks[2] * looks[2]);
                Exact across = looks[0], along = 1.0f;
                y = 0;
                if (length != 0) {
                    const Exact each = 1.0f / length;
                    across *= each, y = kept(0.0f * each), along = looks[2] * each;
                }
                x = kept(-across), y = -y, z = -along, by = (Exact)0.0f + it.by;
            } else {         // (each towards the camera, more the further it is)
                const Exact dx = (Exact)eye[0] - place[0];
                x = kept(dx), y = kept((Exact)eye[1] - place[1]), z = (Exact)eye[2] - place[2];
                const Exact length = root(squared<LENGTH_ORDER>(dx, y, z));
                if (length != 0) {
                    const Exact each = 1.0f / length;
                    x = kept(each * dx), y = kept(y * each), z *= each;
                } else z = 1.0f;
                by = root(squared<LENGTH_ORDER>(x, y, z)) * 0.07f + it.by;
            }
            const float moved_x = kept(x * by), moved_y = kept(y * by);
            place[0] = kept((Exact)moved_x + place[0]), place[1] = kept((Exact)moved_y + place[1]), place[2] = kept(z * by + place[2]);
        }
        if (off <= it.far_off) tell(0x44a120, drawn_by, it.value, place);
    }
};

struct View {
    float planes[6][4];
    const Lamps *lamps;

    // whether some of a box is on the inner side of every plane; `orders`: how the game adds each up
    bool has(const float *low, const float *high, const char *const (&orders)[6]) const {
        for (int p = 0; p < 6; p++) {
            const float *const plane = planes[p];
            const auto share = [&](char axis) { return (Exact)(plane[axis - '0'] > 0 ? low : high)[axis - '0'] * plane[axis - '0']; };
            const char *const o = orders[p];
            if (!(((share(o[0]) + share(o[1])) + share(o[2])) + plane[3] <= 0)) return false;
        }
        return true;
    }
    enum Part { NONE, SOME, ALL };
    // how much of a box is
    Part part_of_box(const float (&low)[3], const float (&high)[3]) const {
        Part part = ALL;
        for (const auto &plane : planes) {
            Exact nearest = plane[3];
            float furthest = plane[3];
            for (int axis = 0; axis < 3; axis++) {
                const bool is_up = plane[axis] > 0;
                nearest += (Exact)(is_up ? low : high)[axis] * plane[axis];
                furthest = kept((Exact)(is_up ? high : low)[axis] * plane[axis] + furthest);
            }
            if (nearest > 0) return NONE;
            if (furthest > 0) part = SOME;
        }
        return part;
    }
};
static_assert(__builtin_offsetof(View, lamps) == 0x60);

struct Cell {
    float low[3], high[3];
    uint32_t lamp, is_used;
};
struct Cells {   // (also each square of the tree)
    uint32_t has_part;          // one bit for each of the four it is divided into
    float lowest, highest;
    uint32_t no, count, more;
    const Cell *cells;

    template <class F> void each(F f) const {
        for (int32_t i = 0; i < (int32_t)count; i++)
            if (cells[i].is_used) f(cells[i]);
    }
    template <class F> void each_part(uint32_t own, F f) const {
        if (has_part & 0xf)
            for (uint32_t i = 0; i < 4; i++)
                if (has_part & (1u << i)) f(i, own * 4 + 1 + i);
    }
};
static_assert(sizeof(Cells) == 0x1c && sizeof(Cell) == 0x20);
const Cells *squares_of(const void *tree) { return *(const Cells *const *)((const uint8_t *)tree + 8); }

// 0x44a320
void __thiscall lamp_drawn(const Lamps *lamps, uint32_t which, uint32_t, uint32_t, uint32_t) {
    g_repeats_zp++;
    lamps->draw<210, 210>(which);
}
// 0x44a750
void __thiscall lamp_in_box_drawn(const View *view, const uint32_t *which, const float *low, const float *high, uint8_t is_looked_at) {
    g_repeats_zp++;
    static const char *const ORDERS[6] = {"201", "210", "210", "201", "021", "210"};
    if (!is_looked_at || view->has(low, high, ORDERS)) view->lamps->draw<201, 210>(*which);
}
// 0x44b360
void __thiscall cells_drawn(const Cells *all, const View *view, uint8_t is_looked_at) {
    g_repeats_zp++;
    static const char *const ORDERS[6] = {"102", "210", "021", "210", "021", "021"};
    all->each([&](const Cell &it) {
        if (!is_looked_at || view->has(it.low, it.high, ORDERS)) view->lamps->draw<12, 210>(it.lamp);
    });
}
// 0x44ba10: a square of the tree that is all in sight
void __thiscall square_drawn(void *tree, uint32_t square, const View *view) {
    g_repeats_zp++;
    const Cells &it = squares_of(tree)[square];
    it.each([&](const Cell &cell) { view->lamps->draw<21, 210>(cell.lamp); });
    it.each_part(square, [&](uint32_t, uint32_t part) { square_drawn(tree, part, view); });
}
// 0x44bd20: one that may be
void __thiscall square_looked_at(void *tree, const View *view, uint32_t square, const float *corner, const float *size) {
    g_repeats_zp++;
    static const char *const ORDERS[6] = {"102", "210", "021", "021", "210", "210"};
    const Cells &it = squares_of(tree)[square];
    it.each([&](const Cell &cell) {
        if (view->has(cell.low, cell.high, ORDERS)) view->lamps->draw<21, 21>(cell.lamp);
    });
    it.each_part(square, [&](uint32_t which, uint32_t part) {
        const float half[2] = {kept((Exact)size[0] * 0.5f), kept((Exact)size[1] * 0.5f)};
        const float at_x = which & 1 ? 0.75f : 0.25f, at_z = which & 2 ? 0.75f : 0.25f;
        const float from[2] = {kept((Exact)at_x * half[0] + corner[0]), kept((Exact)half[1] * at_z + corner[1])};
        const Cells &its = squares_of(tree)[part];
        switch (view->part_of_box({from[0], its.lowest, from[1]}, {kept((Exact)half[0] + from[0]), its.highest, kept((Exact)from[1] + half[1])})) {
        case View::SOME: square_looked_at(tree, view, part, from, half); break;
        case View::ALL: tell<void>(0x44ba10, tree, part, view); break;
        case View::NONE: break;
        }
    });
}

// ---- layers ---------------------------------------------------------------------------------------------------------------------------------
// Puts things in an order in which each comes after those it needs, and as many neighbours as can be together in one layer. The game has it
// twice; only where the fields are and where the spare parts come from differ.
struct List {
    Node head, tail;   // (each without its value's last use: the tail's `next` is always none)
    void clear() { head.next = &tail, head.prev = nullptr, tail.next = nullptr, tail.prev = &head; }
    void add(Node *it) {
        Node *const last = tail.prev;
        it->next = last->next, last->next->prev = it, it->prev = last, last->next = it;
    }
    Node *begin() const { return head.next->next ? head.next : nullptr; }
    static Node *after(const Node *it) { return it->next->next ? it->next : nullptr; }
    Node *with(const void *value) const {
        for (Node *n = begin(); n; n = after(n))
            if (n->value == value) return n;
        return nullptr;
    }
    template <class F> void each(F f) const {   // (`f` may move what it is given to another list)
        for (Node *n = begin(), *next; n; n = next) next = after(n), f(n);
    }
};
static_assert(sizeof(List) == 0x18);

struct Layer {
    List things;
    int32_t pass, level;   // the last search that was here; its place in the order
    List before, behind;   // the layers it needs, those that need it
    Node in_order;
};
static_assert(sizeof(Layer) == 0x5c && __builtin_offsetof(Layer, in_order) == 0x50);
Layer *layer_of(const Node *n) { return (Layer *)n->value; }
struct Need {
    void *first, *then;
};
struct SpareNodes {
    Node **all;
    int32_t used, room;
};

struct Sorter965d90 {
    enum : uint32_t { LAYER_OF_THING = 0x18, NODE_OF_THING = 0xc, FEWEST = 0x133b504, MOVE_BEFORE = 0x965a50, MOVE_AFTER = 0x965b10, MOVE_BACK = 0x965bd0 };
    uint32_t unknown;
    List order;
    int32_t pass;
    Layer *first_moved;
    int32_t steps;

    struct Spare {   // one for all of them
        uint32_t unknown[3];
        Layer **layers;
        int32_t used, room;
        SpareNodes needs, nodes;
    };
    static Spare *spare() { return singleton<Spare *>(0x9653c0); }
    Layer *new_layer() { return of<Layer *>(0x9651d0, spare()); }
    Node *new_node() { return of<Node *>(0x9654f0, spare()); }
    Node *new_need() { return of<Node *>(0x965440, spare()); }
    void give_back() { Spare *const its = spare(); its->used = its->needs.used = its->nodes.used = 0; }
};
static_assert(__builtin_offsetof(Sorter965d90, pass) == 0x1c && __builtin_offsetof(Sorter965d90, steps) == 0x24 && __builtin_offsetof(Sorter965d90::Spare, needs) == 0x18);

struct Sorter42ca70 {
    enum : uint32_t { LAYER_OF_THING = 0x10, NODE_OF_THING = 4, FEWEST = 0x1103bd8, MOVE_BEFORE = 0x42c490, MOVE_AFTER = 0x42c550, MOVE_BACK = 0x42c610 };
    List order;
    int32_t pass;
    Layer *first_moved;
    int32_t steps;
    uint32_t unknown[4];
    struct Chunk {
        Layer layers[64];
        int32_t used;
        Chunk *next;
    } *first_layers, *layers;
    SpareNodes needs, nodes;

    Layer *new_layer() { return of<Layer *>(0x42c9c0, &first_layers); }
    Node *new_node() { return of<Node *>(0x42bff0, this); }
    Node *new_need() { return of<Node *>(0x42bf40, this); }
    void give_back() {
        if (first_layers) layers = first_layers, first_layers->used = 0;
        needs.used = nodes.used = 0;
    }
};
static_assert(__builtin_offsetof(Sorter42ca70, first_layers) == 0x34 && __builtin_offsetof(Sorter42ca70, needs) == 0x3c && __builtin_offsetof(Sorter42ca70, nodes) == 0x48 && __builtin_offsetof(Sorter42ca70::Chunk, used) == 0x1700);

template <class Sorter> Layer *&layer_with(void *thing) { return field<Layer *>(thing, Sorter::LAYER_OF_THING); }

// numbers the layers on from the one before `first`
void numbered_from(Layer *first) {
    const Node *const before = first->in_order.prev;
    int32_t level = before->prev ? layer_of(before)->level + 1 : 0;
    first->level = level;
    for (const Node *n = first->in_order.next; n->next; n = n->next) layer_of(n)->level = ++level;
}
template <class Sorter> void moved_ones_numbered(Sorter &sorter) {
    if (sorter.first_moved) numbered_from(sorter.first_moved);
    sorter.first_moved = nullptr;
}
template <class Sorter> void next_pass(Sorter &sorter) {
    if (sorter.pass++ <= 0x40000000) return;
    sorter.pass = 1;
    sorter.order.each([](Node *n) { layer_of(n)->pass = 0; });
}

// 0x42c610, 0x965bd0: moves a layer back to right after `target`, those between that need it first; not if `target` itself does
template <class Sorter> uint8_t __thiscall layer_moved_back(Sorter *sorter, Layer *it, Layer *target) {
    g_repeats_zp++;
    if (!sorter->first_moved) {
        const Node *const before = it->in_order.prev;
        sorter->first_moved = layer_of(before->prev ? before : sorter->order.head.next);
    }
    for (Node *n = it->behind.begin(); n; n = List::after(n)) {
        Layer *const other = layer_of(n);
        if (other == target) return false;
        if (other->level >= target->level || other->pass >= sorter->pass) continue;
        other->pass = sorter->pass;
        if (!layer_moved_back(sorter, other, target)) return false;
    }
    Node *const n = &it->in_order, *const place = &target->in_order;
    unlink(n);
    n->next = place->next, place->next->prev = n, n->prev = place, place->next = n;
    return true;
}

// all that `from` has goes to `to`, which comes right before it
template <class Sorter> void made_one(Layer *to, Layer *from) {
    if (Node *const n = to->behind.with(from)) unlink(n);
    from->before.each([&](Node *n) {
        if (n->value != to && !to->before.with(n->value)) unlink(n), to->before.add(n);
    });
    from->behind.each([&](Node *n) {
        if (!to->behind.with(n->value)) unlink(n), to->behind.add(n);
    });
    to->before.each([&](Node *n) {
        if (Node *const its = layer_of(n)->behind.with(from)) its->value = to;
    });
    to->behind.each([&](Node *n) {
        if (Node *const its = layer_of(n)->before.with(from)) its->value = to;
    });
    from->things.each([&](Node *n) {
        layer_with<Sorter>(n->value) = to;
        unlink(n), to->things.add(n);
    });
    unlink(&from->in_order);
    int32_t level = to->level;
    for (const Node *n = to->in_order.next; n->next; n = n->next) layer_of(n)->level = ++level;
}

template <class Sorter> void sorted(Sorter &sorter, List &things, const List &needs) {
    int32_t level = 0;
    things.each([&](Node *n) {   // each alone at first
        Layer *const layer = sorter.new_layer();
        Node *const its = sorter.new_node();
        its->value = n->value;
        layer->things.clear(), layer->things.add(its);
        layer_with<Sorter>(n->value) = layer;
        layer->level = level++, layer->pass = 0;
        layer->before.clear(), layer->behind.clear();
        sorter.order.add(&layer->in_order);
    });
    needs.each([&](Node *n) {
        const Need &need = *(const Need *)n->value;
        Layer *const first = layer_with<Sorter>(need.first), *const then = layer_with<Sorter>(need.then);
        if (first->level > then->level) {
            next_pass(sorter);
            tell<uint8_t>(Sorter::MOVE_BEFORE, &sorter, first, then);
            moved_ones_numbered(sorter);
        }
        Node *const before = sorter.new_need();
        before->value = first, then->before.add(before);
        Node *const behind = sorter.new_need();
        behind->value = then, first->behind.add(behind);
        sorter.steps++;
    });
    // neighbours in the list of things go together where nothing has to come between them
    for (const Node *n = things.begin(); n; n = List::after(n), sorter.steps++) {
        const Node *const next = List::after(n);
        if (!next) continue;
        Layer *const ours = layer_with<Sorter>(n->value), *const its = layer_with<Sorter>(next->value);
        if (ours->level != its->level - 1) {
            next_pass(sorter);
            bool is_next = false;
            if (ours->level <= its->level) is_next = tell<uint8_t>(Sorter::MOVE_AFTER, &sorter, its, ours) != 0;
            else if (!ours->before.with(its)) is_next = tell<uint8_t>(Sorter::MOVE_BACK, &sorter, its, ours) != 0;
            moved_ones_numbered(sorter);
            if (!is_next) continue;
        }
        made_one<Sorter>(ours, its);
    }
    things.clear();
    sorter.order.each([&](Node *n) {
        layer_of(n)->things.each([&](Node *its) { things.add(&field<Node>(its->value, Sorter::NODE_OF_THING)); });
    });
    if (sorter.steps < at<int32_t>(Sorter::FEWEST)) at<int32_t>(Sorter::FEWEST) = 0;
    sorter.order.clear();
    sorter.pass = 0;
    sorter.give_back();
    sorter.steps = 0;
}
// 0x965d90
void __thiscall sorted_in_layers(Sorter965d90 *sorter, List *things, const List *needs) {
    g_repeats_zp++;
    sorted(*sorter, *things, *needs);
}
// 0x42ca70: as they are when none needs another
void __thiscall sorted_if_needed(Sorter42ca70 *sorter, List *things, const List *needs) {
    g_repeats_zp++;
    if (needs->begin()) sorted(*sorter, *things, *needs);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x44a320[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x38, 0x8b, 0x45, 0x08, 0x56, 0x8b};
REWRITE("RepeatsZP::LampDrawn", 0x44a320, first_0x44a320, (&lamp_drawn), &g_repeats_zp);
static const uint8_t first_0x44a750[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x38, 0x8a, 0x45, 0x14, 0x84, 0xc0};
REWRITE("RepeatsZP::LampInBoxDrawn", 0x44a750, first_0x44a750, (&lamp_in_box_drawn), &g_repeats_zp);
static const uint8_t first_0x44b360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x8b, 0xd1, 0x8b, 0x4a, 0x10};
REWRITE("RepeatsZP::CellsDrawn", 0x44b360, first_0x44b360, (&cells_drawn), &g_repeats_zp);
static const uint8_t first_0x44ba10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0x7d};
REWRITE("RepeatsZP::SquareDrawn", 0x44ba10, first_0x44ba10, (&square_drawn), &g_repeats_zp);
static const uint8_t first_0x44bd20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x8b, 0x55, 0x0c, 0x6b, 0xd2};
REWRITE("RepeatsZP::SquareLookedAt", 0x44bd20, first_0x44bd20, (&square_looked_at), &g_repeats_zp);
static const uint8_t first_0x965bd0[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x20, 0x85};
REWRITE("RepeatsZP::LayerMovedBack", 0x965bd0, first_0x965bd0, (&layer_moved_back<Sorter965d90>), &g_repeats_zp);
static const uint8_t first_0x42c610[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x1c, 0x85};
REWRITE("RepeatsZP::LayerMovedBack42", 0x42c610, first_0x42c610, (&layer_moved_back<Sorter42ca70>), &g_repeats_zp);
static const uint8_t first_0x965d90[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x38, 0x8b};
REWRITE("RepeatsZP::SortedInLayers", 0x965d90, first_0x965d90, (&sorted_in_layers), &g_repeats_zp);
static const uint8_t first_0x42ca70[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x10, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x08, 0x8b};
REWRITE("RepeatsZP::SortedIfNeeded", 0x42ca70, first_0x42ca70, (&sorted_if_needed), &g_repeats_zp);
