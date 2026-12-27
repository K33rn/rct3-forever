// More of the kind before: copies of a mesh made, added to their lists, drawn and ended, a tree of threes, room found in a page, looks set for a draw, a file asked
// for in parts, an effect begun with its parts, buildings put down from a plan, names kept with their numbers, what is most used in an area, points and who is told of them.
#include "drawn_together.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzp;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
int32_t lesser(int32_t a, int32_t b) { return a < b ? a : b; }
int32_t larger(int32_t a, int32_t b) { return a > b ? a : b; }
uint8_t *ready(uint8_t *thing) {
    made_known(thing);
    return thing;
}
uint32_t shape_of(uint32_t kind, void *corners, void *triangles, uint32_t many, uint32_t least = 0, uint32_t most = 0) {
    return ((uint32_t(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(kind, corners, triangles, many, least, most, 0, 0, 0, 0);
}
void shown_once(uint32_t shape, uint32_t stats, uint32_t how) {   // drawn, counted and let go
    enum : uint32_t { DRAWN = 0x44, LET_GO = 4 };
    void *const its = (void *)(uintptr_t)shape;
    ask(at<void *>(DEVICE), DRAWN, its);
    tell(0xcd63a0, (void *)(uintptr_t)stats, its, how);
    if (!--in<uint16_t>(its, 4)) ask(its, LET_GO);
}
const uint32_t LISTS = 3, ITS_STATS = 0x1408b88;

// Copies of one mesh. All things are in one pool; a list here has those that are of its mesh, drawn a page at a time.
struct Copy {
    struct Part { void *list; int32_t is_listed, place; };
    uint8_t is_used, unknown1[0xf];
    uint32_t place[0x10];
    uint8_t is_still, unknown51[3];
    float size;
    uint8_t is_shown, unknown59[3];
    uint32_t more[2];
    Part *parts;
    int32_t many, room;
};
static_assert(sizeof(Copy) == 0x70 && offsetof(Copy, size) == 0x54 && offsetof(Copy, more) == 0x5c && offsetof(Copy, parts) == 0x64);
struct CopyPool {
    Copy *all;
    const int32_t *unused;
    int32_t used, room;
    uint8_t unknown[0x48];
    void **lists;
};
static_assert(offsetof(CopyPool, lists) == 0x58);
struct CopyShape { void *corners; uint32_t unknown; int32_t many; uint32_t unknownc; };
struct CopyShapes { CopyShape *all; int32_t many; };
struct CopyList {
    struct Mesh { uint32_t unknown[5], look; int32_t corners, indices; uint32_t unknown20; const uint32_t *triangles; };
    struct Page { uint32_t draws_with, unknown4; void *corners; void *its; };
    uint32_t unknown0[2];
    int32_t which;
    const Mesh *mesh;
    void **texture;
    uint32_t unknown14[2];
    const CopyShapes *shapes;
    int32_t at_once;
    uint32_t unknown24[6];
    int32_t pages_many;
    uint32_t unknown40;
    Page **pages;
    int32_t last_shape;
    int32_t many, room;
    int32_t *all;
};
static_assert(offsetof(CopyList::Mesh, triangles) == 0x24 && offsetof(CopyList, pages_many) == 0x3c && offsetof(CopyList, pages) == 0x44 && offsetof(CopyList, last_shape) == 0x48 && offsetof(CopyList, all) == 0x54);
Copy *all_copies() { return *called<Copy **>(0xcec500); }

// ---- 0xcedf80 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall copy_made(CopyPool *self, const uint32_t *place, uint8_t *model, const uint32_t *colours, uint8_t is_still, uint32_t more, uint32_t more_yet) {   // its number
    g_repeats_zzzzzp++;
    enum : uint32_t { PARTS_MANY = 0x24, PARTS = 0x28, ITS_LOOK = 4, USED = 0x10, NO_LOOK = 0x1310e60 };
    if (self->used >= self->room) tell(0xcebe40, self, self->room > 0 ? self->room * 2 : 200);
    const int32_t which = self->unused[self->room - self->used - 1];
    const auto its = [&]() -> Copy & { return self->all[which]; };
    its().is_used = 1;
    self->used++;
    memcpy(its().place, place, sizeof its().place);
    its().is_still = is_still;
    its().size = 1;
    its().is_shown = 1;
    its().more[0] = more, its().more[1] = more_yet;
    if (in<int32_t>(model, PARTS_MANY) > its().room) {
        freed(its().parts);
        its().parts = (Copy::Part *)room_for_many(in(model, PARTS_MANY) * sizeof(Copy::Part));
        its().room = in(model, PARTS_MANY);
    }
    its().many = in(model, PARTS_MANY);
    for (int32_t i = 0; i < in<int32_t>(model, PARTS_MANY); i++) {
        void *look = in<void *>(in<void **>(model, PARTS)[i], ITS_LOOK);
        if (!look) look = at<void *>(NO_LOOK);
        const uint32_t used = in(look, USED);   // (which of the three colours it is in)
        const uint32_t key = ((used & 4 ? colours[2] : 0) << 5 | (used & 2 ? colours[1] : 0)) << 5 | (used & 1 ? colours[0] : 0);
        const uint32_t list = tell(0xcec590, self, model, i, key);
        its().parts[i].list = self->lists[list];
        tell(0xcedb50, self->lists[list], which);
    }
    return which;
}

// ---- 0xcecee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall copy_listed(CopyList *self, int32_t which) {   // more pages when they are full; those that are waiting are put in theirs again when a page's shape changes
    g_repeats_zzzzzp++;
    const auto part_in = [self](Copy &its) -> Copy::Part & { return its.parts[self->which]; };
    const auto shape_set = [self](int32_t page, int32_t shape) { tell(0xce9710, self->pages[page], &self->shapes->all[shape]); };
    const auto put_in = [&](int32_t one) {
        const Copy::Part &part = part_in(all_copies()[one]);
        if (part.is_listed != 1) return;
        const int32_t page = part.place / self->at_once, place = part.place % self->at_once;
        tell(0xe04540, self->pages[page]->its, place);
    };
    Copy &its = all_copies()[which];
    if (self->many >= self->room) {
        const int32_t room = self->many ? self->many * 2 : 200;
        int32_t *const old = self->all;
        self->all = (int32_t *)room_for_many(room * 4);
        for (int32_t i = 0; i < self->many; i++) self->all[i] = old[i];
        freed(old);
        self->room = room;
    }
    self->all[self->many] = which;
    part_in(its).is_listed = 1;
    part_in(its).place = self->many;
    self->many++;
    const int32_t pages = (self->at_once + self->many - 1) / self->at_once;
    if (pages > self->pages_many) {
        if (self->pages_many && self->last_shape != self->shapes->many - 1) {   // the last one is full now
            shape_set(self->pages_many - 1, self->shapes->many - 1);
            for (int32_t i = 0; i < self->shapes->all[self->last_shape].many; i++) put_in(self->all[self->pages_many * self->at_once + i]);
        }
        int32_t page = self->pages_many;
        tell(0xcebc50, self, pages);
        for (; page < self->pages_many - 1; page++) shape_set(page, self->shapes->many - 1);
        self->last_shape = 0;
        shape_set(self->pages_many - 1, 0);
    }
    const int32_t last = self->pages_many - 1;
    const int32_t left = self->many - last * self->at_once;
    const int32_t before = self->shapes->all[self->last_shape].many;
    if (left > before) {
        do self->last_shape++;
        while (left > self->shapes->all[self->last_shape].many);
        if (self->shapes->all[self->last_shape].many != before) {
            shape_set(last, self->last_shape);
            for (int32_t i = 0; i < before; i++) put_in(self->all[(self->pages_many - 1) * self->at_once + i]);
        }
    }
    put_in(which);
}

// ---- 0xcec9b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall copies_drawn_paged(CopyList *self) {   // page by page, the triangles of those that are shown
    g_repeats_zzzzzp++;
    enum : uint32_t { DRAWS_WITH = 0xac, CORNERS_OF = 0x10f4688 };
    if (self->many <= 0) return;
    of(0xcec7c0, self);
    void *const device = at<void *>(DEVICE);
    const uint32_t texture = of(0xcc1c60, *self->texture);
    const uint32_t look = self->mesh->look;
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t begun = tell(0x8534a0, state, &look, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, DRAWS_WITH, texture, begun);
    of(0xcd6480, (void *)(uintptr_t)ITS_STATS);
    const auto is_shown = [self](int32_t i) {
        const int32_t which = self->all[i];
        return all_copies()[which].is_shown;
    };
    int32_t left = self->many, first = 0;
    for (int32_t page = 0; page < self->pages_many; page++) {
        const int32_t most = page < self->pages_many - 1 ? self->at_once : self->shapes->all[self->last_shape].many;
        const int32_t end = first + lesser(left, most);
        int32_t shown = 0;
        for (; first < end; first++)
            if (is_shown(first)) shown++;
        const uint32_t indices = self->mesh->indices * shown;
        if (indices) {
            Buffer triangles = {((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(indices, LISTS), indices};
            const bool are_there = triangles.filled<uint16_t>([&](uint16_t *to) {
                uint16_t before = 0;
                for (int32_t i = 0; shown > 0; i++) {   // (from the first of all, whatever the page)
                    if (is_shown(i)) {
                        shown--;
                        for (int32_t k = 0; k < self->mesh->indices; k++) *to++ = (uint16_t)self->mesh->triangles[k] + before;
                    }
                    before += self->mesh->corners;
                }
            });
            if (are_there) {
                const CopyList::Page &its = *self->pages[page];
                const uint32_t many = at(CORNERS_OF + its.draws_with * 4);
                void *const corners = its.corners;
                shown_once(shape_of(LISTS, in<void *>(tell<void *>(0xcef8d0, called<void *>(0xcefbb0), corners), 4), triangles.its, indices, 0, many), ITS_STATS, 0);
            }
            triangles.released();
        }
        first = end;
        left -= self->at_once;
    }
}

// ---- 0xced240 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall copy_pool_ended(uint8_t *self) {
    g_repeats_zzzzzp++;
    enum : uint32_t { MESHES = 0x10, NAMES = 0x28, TABLES = 0x40, LISTS_AT = 0x58, UNUSED = 4 };
    CopyPool &pool = *(CopyPool *)self;
    const auto many = [self](uint32_t list, uint32_t after) { return in<int32_t>(self, list + after); };
    const auto gone = [&](uint32_t list, uint32_t after, auto end) {
        for (int32_t i = 0; i < many(list, after); i++)
            if (void *const its = in<void **>(self, list)[i]) {
                end(its);
                destroyed(its);
            }
    };
    const auto each_gone = [](void *all, uint32_t size, uint32_t before, uint32_t end) {   // (how many they are is kept before them)
        if (!all) return;
        uint32_t *const room = (uint32_t *)((uint8_t *)all - before);
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, end);
        freed(room);
    };
    for (int32_t i = 0; i < pool.room; i++) freed(pool.all[i].parts);
    gone(MESHES, 0x10, [](void *its) { of(0xceff10, its); });
    for (int32_t i = 0; i < many(NAMES, 0x10); i++) destroyed(in<void **>(self, NAMES)[i]);
    gone(TABLES, 0x10, [&](void *its) { each_gone(*(void **)its, 0x10, 4, 0xce9610); });
    gone(LISTS_AT, 0x18, [](void *its) { of(0xcec270, its); });
    static const uint8_t ROOMS[] = {0x78, 0x7c, 0x88, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x40, 0x44, 0x48, 0x4c, 0x28, 0x2c, 0x30, 0x34, 0x10, 0x14, 0x18, 0x1c};
    for (const uint8_t room : ROOMS) freed(in<void *>(self, room));
    each_gone(pool.all, sizeof(Copy), 0x10, 0xce95e0);
    if (void *const unused = in<void *>(self, UNUSED)) freed(unused);
}

// ---- 0xbe7e00 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct TreeNode {   // two or three branches, each by the least of what is under it
    struct Branch { uint32_t key, value; TreeNode *its; };
    struct Tree { uint32_t unknown; TreeNode *top; } *tree;
    TreeNode *above;
    Branch all[3];
};
static_assert(sizeof(TreeNode) == 0x2c);
void __thiscall branch_added(TreeNode *self, uint32_t where, uint32_t key, uint32_t value, TreeNode *its) {   // before the one at `where` / 2: a node that is full becomes two
    g_repeats_zzzzzp++;
    enum : uint32_t { FIRST = 0, SECOND = 2, THIRD = 4, LAST = 6 };
    const auto new_node = [](TreeNode::Tree *tree, TreeNode *above) {
        TreeNode *const node = tell<TreeNode *>(0xbe7950, tree, tree, above);
        node->all[2] = {};
        return node;
    };
    TreeNode *node = self;
    TreeNode::Branch added = {key, value, its};
    while (node->all[2].key) {
        TreeNode::Branch(&all)[3] = node->all;
        TreeNode *const more = new_node(node->tree, node->above);
        switch (where) {
        case FIRST:
            more->all[0] = all[1], more->all[1] = all[2];
            all[1] = all[0], all[0] = added;
            of(0xbe7a90, node);
            break;
        case SECOND:
            more->all[0] = all[1], more->all[1] = all[2];
            all[1] = added;
            break;
        case THIRD: more->all[0] = added, more->all[1] = all[2]; break;
        case LAST: more->all[0] = all[2], more->all[1] = added; break;
        }
        for (uint32_t i = 0; i < 2; i++)
            if (more->all[i].its) more->all[i].its->above = more;
        all[2] = {};
        TreeNode *const above = node->above;
        if (!above) {
            TreeNode *const top = new_node(node->tree, nullptr);
            top->all[0] = {all[0].key, all[0].value, node};
            top->all[1] = {more->all[0].key, more->all[0].value, more};
            node->tree->top = top;
            more->above = node->above = top;
            return;
        }
        where = above->all[0].its == node ? SECOND : above->all[1].its == node ? THIRD : LAST;
        added = {more->all[0].key, more->all[0].value, more};
        node = above;
    }
    TreeNode::Branch(&all)[3] = node->all;
    if (where == FIRST) {
        all[2] = all[1], all[1] = all[0], all[0] = added;
        of(0xbe7a90, node);
    } else if (where == SECOND) all[2] = all[1], all[1] = added;
    else all[2] = added;
}

// ---- 0x80e650 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct PageRoom {   // a part of a page, whole or cut in two
    PageRoom *above, *parts[2];
    int32_t x, y, wide, high, first_used, last_used;
    uint8_t is_whole, unknown25[3];
    void *what;
};
static_assert(sizeof(PageRoom) == 0x2c);
PageRoom *__thiscall room_found(PageRoom *self, void *what, int32_t wide, int32_t high, int32_t when) {   // cut from the first that is large enough, along its longer rest
    g_repeats_zzzzzp++;
    PageRoom *room = self;
    while (room->is_whole) {
        if (room->what || wide > room->wide || high > room->high) return nullptr;
        const int32_t right = room->wide - wide, below = room->high - high;
        room->first_used = room->last_used = when;
        if (!right && !below) {
            room->what = what;
            return room;
        }
        room->is_whole = false;
        for (PageRoom *&part : room->parts) {
            PageRoom *const its = (PageRoom *)memory(sizeof(PageRoom));
            if (its) {
                its->above = its->parts[0] = its->parts[1] = nullptr;
                its->is_whole = true;
                its->what = nullptr;
            }
            part = its;
            part->above = room;
            part->first_used = part->last_used = when;
        }
        const auto placed = [](PageRoom *part, int32_t x, int32_t y, int32_t its_wide, int32_t its_high) { part->x = x, part->y = y, part->wide = its_wide, part->high = its_high; };
        const int32_t x = room->x, y = room->y;
        const bool is_across = !right || (below && right <= below);
        const bool is_exact = !right || !below;   // (then the part to use is the second)
        placed(room->parts[!is_exact], is_across ? x : x + wide, is_across ? y + high : y, is_across ? room->wide : right, is_across ? below : room->high);
        placed(room->parts[is_exact], x, y, is_across ? room->wide : wide, is_across ? high : room->high);
        room = room->parts[is_exact];
    }
    PageRoom *found = nullptr;
    for (uint32_t i = 0; i < 2 && !found; i++) found = tell<PageRoom *>(0x80e650, room->parts[i], what, wide, high, when);
    if (found && when > room->last_used) room->last_used = when;
    return found;
}

// ---- 0x853800 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall look_set(uint8_t *self, uint32_t texture, int32_t way, uint32_t how, const uint32_t *colour) {   // once for the same, but for the way that has a colour
    g_repeats_zzzzzp++;
    enum : uint32_t { ITS_LOOK = 0x20, LAST = 0x28, DRAWS_WITH = 0xac };
    enum : int32_t { PLAIN = 1, OTHER, CUT, COLOURED };
    struct Last { uint32_t texture; int32_t way; uint32_t how; } &last = in<Last>(self, LAST);
    if (last.texture == texture && last.way == way && last.how == how && way != COLOURED) return;
    last = {texture, way, how};
    if (way < PLAIN || way > COLOURED) return;
    void *const device = at<void *>(DEVICE);
    const uint32_t look = way == PLAIN ? in(self, ITS_LOOK) : how, one = 1, other_one = 1, none = 0, coloured = way == COLOURED ? *colour : 0;
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    uint32_t begun;
    if (way == PLAIN) begun = tell(0x431070, state, &look, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    else if (way == OTHER) begun = tell(0x8534a0, state, &look, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    else if (way == CUT) begun = tell(0x499160, state, &look, &one, &none, u, u, u, u, u, u, u, u, u, u, u, u, u);
    else begun = tell(0x5bab50, state, &look, &one, &other_one, &coloured, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, DRAWS_WITH, last.texture, begun);
    of(0xcd6480, (void *)(uintptr_t)ITS_STATS);
}

// ---- 0xcbdd20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall condition_read(uint8_t *self, uint32_t kind, int32_t value) {   // the next word of an #if: worked out as it comes, each step kept until what it is of is known
    g_repeats_zzzzzp++;
    enum : uint32_t { WRONG, OPENED, NUMBER, OPENS, CLOSES, NOT, ADDED, TAKEN, SAME, OTHER, BOTH, EITHER, MORE, NOT_LESS, LESS, NOT_MORE, STEPS = 0x44 };
    struct Step { uint32_t kind; int32_t value; };
    struct Steps { int32_t many; uint32_t unknown[2]; Step *all; } &steps = in<Steps>(self, STEPS);
    const auto last = [&]() -> Step & { return steps.all[steps.many - 1]; };
    const auto begun = [&](uint32_t what) {
        tell(0xcbcf50, &steps, steps.many + 1);
        steps.all[steps.many] = {what, 0};
        steps.many++;
    };
    const auto wrong = [&] {
        steps.many = 0;
        begun(WRONG);
    };
    if (kind == OPENS) return begun(OPENED);
    if (kind == NOT) return begun(NOT);
    if (kind == CLOSES) {
        if (last().kind != NUMBER) return wrong();
        value = last().value;
        steps.many--;
    } else if (kind >= ADDED && kind <= NOT_MORE) {   // (put over the number it is after)
        if (last().kind != NUMBER) return wrong();
        last().kind = kind;
        return;
    } else if (kind != NUMBER) return wrong();
    for (; last().kind == NOT; steps.many--) value = !value;
    const int32_t before = last().value;
    int32_t now;
    switch (last().kind) {
    case OPENED: now = value; break;
    case ADDED: now = before + value; break;
    case TAKEN: now = before - value; break;
    case SAME: now = before == value; break;
    case OTHER: now = before != value; break;
    case BOTH: now = before && value; break;
    case EITHER: now = before || value; break;
    case MORE: now = before > value; break;
    case NOT_LESS: now = before >= value; break;
    case LESS:   // (the same as the next)
    case NOT_MORE: now = before <= value; break;
    default: return wrong();
    }
    last() = {NUMBER, now};
}

// ---- 0xbfbee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall surfaces_looked_at(uint8_t *self) {   // what is drawn on, by its size and kind, and a picture to draw on where one is needed
    g_repeats_zzzzzp++;
    enum : uint32_t { SHARED = 0x14, ITS_KIND = 0x18, NOW_ITS = 0x1c, NOW = 0x20, SURFACE = 0x48, SCREEN = 0x34, KEPT = 0x4c, KEPT_HOW = 0x5c, KEPT_ITS = 0x60, SHOWN = 0x64, SHOWN_ITS = 0x78, HOW = 0x7c };
    enum : uint32_t { GRAPHICS = 0x24c, KIND = 0x3b8, KINDS = 0x450, PICTURES = 0x470, DRAWN_ON = 0x98, LOOKED_AT = 0x30 };   // of what all share, and of Direct3D
    enum : uint32_t { OWN = 1, HAS_SHOWN = 2, IS_SHOWN = 4, KEEPS = 8 };
    struct Look { uint32_t wide, high, format; uint8_t is_made, unknown[3]; uint32_t how; };
    struct { uint32_t format, unknown[5], wide, high; } its;
    static_assert(sizeof(Look) == 0x14 && sizeof its == 0x20);
    void *const shared = in<void *>(self, SHARED);
    com(in<void *>(shared, GRAPHICS), DRAWN_ON, 0u, self + SURFACE);
    com(in<void *>(self, SURFACE), LOOKED_AT, &its);
    Look &screen = in<Look>(self, SCREEN), &now = in<Look>(self, NOW), &kept_one = in<Look>(self, KEPT), &shown = in<Look>(self, SHOWN);
    const auto format_found = [&](Look &look) { look.format = tell(0xc04060, in<void *>(shared, KINDS), in(shared, KIND), look.format, in(self, ITS_KIND)); };
    const auto picture_of = [&](Look &look) { return tell(0xc5c670, in<void *>(shared, PICTURES), &look); };
    const bool is_own = in(self, HOW) & OWN;
    screen.wide = its.wide, screen.high = its.high;
    screen.format = of(0xbd3dc0, (void *)(uintptr_t)its.format);
    screen.is_made = 0;
    screen.how = !is_own && in(self, HOW) & HAS_SHOWN ? in(self, KEPT_HOW) : 0;
    now = screen;
    format_found(now);
    if (is_own && in(self, HOW) & HAS_SHOWN) {
        in(self, HOW) |= IS_SHOWN;
        kept_one.wide = screen.wide, kept_one.high = screen.high, kept_one.format = screen.format, kept_one.is_made = screen.is_made;
        if (kept_one.format && !screen.is_made) in(self, KEPT_ITS) = picture_of(kept_one);
        shown = kept_one;
        format_found(shown);
        if (shown.format && !shown.is_made) in(self, SHOWN_ITS) = picture_of(shown);
        if (!(in(self, HOW) & KEEPS)) now.format = 0;
    }
    if (now.format && !now.is_made) in(self, NOW_ITS) = picture_of(now);
}

// ---- 0xc53340 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall read_asked(uint8_t *self, uint32_t from, void *to, int32_t size, float after, uint32_t is_timed, void *told) {   // its number, by which it is waited for
    g_repeats_zzzzzp++;
    enum : uint32_t { HOW = 0x10, STATE = 0x14, LOCK = 0x28, OPENED = 0x4c, FIRST = 0x60, LAST = 0x64, NEXT = 0x6c, TELLS = 0xb0, ALL = 0xcc, ASKED = 0xe4, NOW = 0x10f3204, READS = 0x13e6c90, REQUEST_SIZE = 0x30 };
    enum : uint32_t { IS_PAUSED = 1 << 1, IS_ENDING = 1 << 11, IS_FIRST_OWN = 1 << 12, IS_ENDED = 1 << 13, IS_ASKED_LATE = 1 << 18, IS_TIMED = 1 << 21 };
    enum : uint32_t { WAITS = 5, ENDS = 6 };
    enum : uint32_t { LOCKED = 8, UNLOCKED = 4 };
    const float MILLIONTHS = -1000000;
    if (in(self, HOW) & IS_ENDED) return 0;
    ask(in<void *>(self, LOCK), LOCKED);
    if (in(self, HOW) & IS_ENDING) {
        if (in(self, STATE)) in(self, HOW) |= IS_ASKED_LATE;
        else if (!(in(self, HOW) & IS_PAUSED)) in(self, STATE) = ENDS;
    }
    int32_t when = at<int32_t>(NOW);
    if ((uint8_t)is_timed || in(self, HOW) & IS_TIMED) {
        when -= whole((Exact)after * MILLIONTHS);
        after = 0;
    }
    if (!when) when = 1;
    void *const room = of<void *>(0xc50920, (void *)REQUEST_SIZE);
    uint8_t *const request = room ? tell<uint8_t *>(0xc51870, room, self + ALL, to, size, from, is_timed, &when, after, told ? told : in<void *>(self, TELLS)) : nullptr;
    const uint32_t asked = ++in(self, ASKED);
    const uint32_t its = in(request, 0xc);
    if (!in(self, STATE)) {
        const bool is_first = in(self, HOW) & IS_FIRST_OWN && !told && asked == 1;
        bool waits = true;
        if (!is_first) at(READS)++;
        of(0xc51b10, self);
        if (is_first) {   // the first bytes go into a block of its own
            struct Block { uint8_t is_needed, unknown[0xb]; int32_t whole; uint32_t unknown10; int32_t from, to; } &next = in<Block>(self, NEXT);
            of(0xc50490, self);
            tell(0xc51e00, self + OPENED, &next);
            if (in(self, LAST) == in(self, FIRST)) in(self, HOW) &= ~IS_FIRST_OWN;
            if (next.to - next.from == next.whole) of(0xc51c80, self);
            else at(READS)++;
            waits = next.is_needed;
        }
        if (waits && !(in(self, HOW) & IS_PAUSED)) in(self, STATE) = WAITS;
    }
    ask(in<void *>(self, LOCK), UNLOCKED);
    return its;
}

// ---- 0xcb2c60 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall shaders_read(uint8_t *self, void *file) {   // two lists of them, made ready if there is a card to make them for; the first of each list is none
    g_repeats_zzzzzp++;
    enum : uint32_t { MANY = 0xc, FIRST = 0x14, SECOND = 0x24, CARD = 0x34, MARK = 0x54443344, FIRST_MADE = 0x16c, SECOND_MADE = 0x1a8 };
    struct Shader { uint8_t *code; uint32_t made; };
    struct List { uint32_t many, room, unknown; Shader **all; };
    struct { uint32_t mark, many[2]; } start;
    const auto reads = [file](void *to, uint32_t size) { return tell(0xbe5020, file, to, size) == size; };
    const auto wrong = [self] {
        of(0xcb2660, self);
        return false;
    };
    const auto list_read = [&](List &list, uint32_t many, uint32_t grown, uint32_t made) {
        const auto kept = [&](Shader *one) {
            tell(grown, &list, list.many + 1);
            list.all[list.many] = one;
            list.many++;
        };
        kept(nullptr);
        for (uint32_t i = 1; i < many; i++) {
            uint32_t size;
            if (!reads(&size, sizeof size)) return false;
            uint8_t *const code = (uint8_t *)room_for_many(size);
            if (!reads(code, size)) {
                freed(code);
                return false;
            }
            Shader *const one = (Shader *)memory(sizeof(Shader));
            one->code = code, one->made = 0;
            if (void *const card = in<void *>(self, CARD)) com(card, made, code, &one->made);
            kept(one);
        }
        return true;
    };
    of(0xcb2660, self);
    if (!reads(&start, sizeof start) || start.mark != MARK) return false;
    in(self, MANY) = start.many[0];
    tell(0xcb22a0, self + FIRST, start.many[0]);
    if (!list_read(in<List>(self, FIRST), start.many[0], 0xcb28e0, FIRST_MADE)) return wrong();
    in(self, MANY + 4) = start.many[1];
    List &second = in<List>(self, SECOND);
    freed(second.all);
    second.many = 0, second.room = start.many[1];
    second.all = second.room ? (Shader **)room_for_many(second.room * 4) : nullptr;
    if (!list_read(second, start.many[1], 0xcb2940, SECOND_MADE)) return wrong();
    return true;
}

// ---- 0x8699c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effect_begun(uint8_t *self) {   // each of its parts told where it is, and what goes with it begun
    g_repeats_zzzzzp++;
    enum : uint32_t { DESIGN = 0xc, ITS = 0x10, HOW = 0x14, PARTS = 0x18, SOUND = 0x28, PLACE = 0x30, SCALE = 0x48, IS_ENDED = 0x4c, WITH = 0x50, OF_WHAT = 0xac, ROW = 0x100, MORE = 0x144 };
    enum : uint32_t { MODEL = 0, SPARKS = 2, SHAPES = 3, WORLD = 0x12f018c, SOUNDS = 0xbc, NONE = ~0u };
    struct Design { uint32_t unknown; float size; uint32_t unknown8[3]; int32_t many; const uint32_t *const *all; } *const &design = in<Design *>(self, DESIGN);
    static_assert(offsetof(Design, many) == 0x14);
    if (in(self, IS_ENDED)) return;
    alignas(16) uint32_t place[0x10];
    tell(0x860790, self, place);
    if (in(self, SOUND) != NONE) tell(0x8a0530, in<void *>(at<void *>(WORLD), SOUNDS), in(self, SOUND));
    uint32_t *const parts = &in(self, PARTS);
    for (int32_t i = 0; i < design->many; i++) {
        if (parts[i] == NONE) continue;
        const uint32_t *const its = design->all[i];
        void *const models = at<void *>(POOL);
        switch (*its) {
        case SPARKS:
            if (!i && in(self, HOW) >> 4 & 1) {
                void *const drawn = tell<void *>(0x40be00, models, parts[0]);
                tell(0xcd88e0, drawn, self + PLACE);
            } else {
                tell(0x40cbc0, models, parts[i]);
                parts[i] = tell(0x40d540, at<void *>(POOL), place, design->all[i], self + PLACE, 0u);
                __builtin_debugtrap();   // (the original stops here: no effect does this)
            }
            break;
        case SHAPES: tell(0x40c1b0, models, parts[i], place, in(self, OF_WHAT), self + PLACE, in(self, SCALE), self); break;
        case MODEL: {
            tell(0xce9000, called<void *>(0xce7cc0), parts[i]);
            const Design &now = *design;
            const uint32_t size = field<uint32_t>((void *)&now, 4), with = in(self, WITH);
            const uint32_t which = now.all[i][2];
            const uint32_t is_far = of(0x860760, self);
            parts[i] = tell(0xce8b00, called<void *>(0xce7cc0), which, place, in(self, OF_WHAT), self + PLACE, in(self, SCALE), is_far, size, self, with);
            break;
        }
        }
    }
    if (in(self, SOUND) == NONE) return;
    enum : uint32_t { ROWS = 0x78, ALL_ROWS = 0x10, ROW_SIZE = 0x90, AT_ROW = 0x10, IS_PLAIN = 0x13d3184, HAS_FAR = 0x10edc30 };
    const float SMALL = 0.01f;
    void *const sounds = in<void *>(at<void *>(WORLD), SOUNDS);
    uint32_t row[2] = {};
    if (in(self, ROW) != NONE) {
        uint8_t *const all = in<uint8_t *>(in<void *>(called<void *>(0x425920), ROWS), ALL_ROWS);
        memcpy(row, all + in(self, ROW) * ROW_SIZE + AT_ROW, sizeof row);
    }
    const uint32_t is_far = at(IS_PLAIN) != 1 && design->size > SMALL && at(HAS_FAR);
    const uint32_t how = in(self, HOW) >> 3 & 0xffffff01;
    in(self, SOUND) = tell(0x89fef0, sounds, self, design, in(self, ITS), place, self + PLACE, in(self, SCALE), row[0], row[1], in(self, OF_WHAT), parts[0], parts[1], parts[2], parts[3], in(self, MORE), in(self, MORE + 8), in(self, MORE + 4), is_far, how);
}

// ---- 0xa06b10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall plan_shown(uint8_t *self, uint8_t is_for_good) {   // its buildings where they would be, those that would be off the land hidden
    g_repeats_zzzzzp++;
    enum : uint32_t { TURN = 0x14, STATE = 4, HIGHER = 0x10, X = 0x18, Z = 0x1c, X_BY = 0x20, Z_BY = 0x24, X_BY_Z = 0x28, Z_BY_Z = 0x2c, KINDS = 0x34, BUILDINGS = 0x44, BUILDING_SIZE = 0x14, LAND = 0x54 };
    enum : uint32_t { SIZE = 0x9c, WIDE = 0x10, HIGH = 0x14, HOW = 0x58, IS_LIFTED = 0x131, IS_GHOST = 1 };
    struct Entry { uint32_t unknown[5]; int32_t x, z, y; uint32_t turn, kind; uint32_t unknown28[4]; };
    static_assert(sizeof(Entry) == 0x38);
    struct Plan { uint32_t unknown[0x1a]; const Entry *all; int32_t many; };
    static_assert(offsetof(Plan, all) == 0x68);
    of(0x841750, self);
    if (is_for_good) {
        uint8_t *const park = the_park();
        tell(0x6bce00, park, of(0xa06380, self), 3u, 1u, 0u);
    }
    const uint8_t *const land = in<uint8_t *>(ready(called<uint8_t *>(0x40a090)), LAND);
    const int32_t land_wide = land[4], land_high = land[5];
    const auto plan = [self]() -> const Plan & { return *in<const Plan *>(self, 0); };
    for (int32_t i = 0; i < plan().many; i++) {
        void *const holder = in<uint8_t *>(self, BUILDINGS) + i * BUILDING_SIZE + 4;
        if (!has_object(holder)) continue;
        uint8_t *const its = part_of(holder, ATTRACTION);
        const Entry &entry = plan().all[i];
        if (its[IS_LIFTED]) tell(0x828860, its, 0u);
        else of(0x82bce0, its);
        const int32_t turn = (int32_t)(entry.turn + in(self, TURN)) % 4;
        int32_t x = in<int32_t>(self, X_BY) * entry.x + in<int32_t>(self, X_BY_Z) * entry.z + in<int32_t>(self, X);
        int32_t z = in<int32_t>(self, Z_BY) * entry.x + in<int32_t>(self, Z_BY_Z) * entry.z + in<int32_t>(self, Z);
        const uint8_t *const size = in<uint8_t *>(its, SIZE);
        const int32_t wide = field<int32_t>((void *)size, WIDE), high = field<int32_t>((void *)size, HIGH);
        const bool is_across = entry.turn % 2;   // (from its other corner when the plan is turned)
        const int32_t one = is_across ? 1 - high : wide - 1, other = is_across ? wide - 1 : high - 1;
        switch (in(self, TURN)) {
        case 1: z += one; break;
        case 2: x += one, z -= other; break;
        case 3: x -= other; break;
        }
        const bool is_turned = turn == 1 || turn == 3;
        if (x >= 0 && (is_turned ? high : wide) + x <= land_wide && z >= 0 && (is_turned ? wide : high) + z <= land_high) {
            tell(0x82ed70, its, x, z);
            tell(0x82edd0, its, entry.y + in<int32_t>(self, HIGHER), 0u);
            tell(0x82eeb0, its, turn);
            tell(0x82ef00, its, in(self, KINDS + entry.kind * 4));
            of(0x82b5c0, its);
        } else tell(0x828860, its, 1u);
        uint32_t state = 0;
        if (is_for_good) in(its, HOW) &= ~IS_GHOST;
        else {
            in(its, HOW) |= IS_GHOST;
            state = in(self, STATE) == 1 ? 3 : 2;
        }
        tell(0x82fc00, its, state);
    }
}

// ---- 0x4f3f40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall choice_pressed(uint8_t *self, void *button) {   // one of the buttons that say what a guest wears: the nearest there is with it is shown
    g_repeats_zzzzzp++;
    enum : uint32_t { WHOLE = 0xd4, STATE = 0x144, CHOICES = 0x510, ALL_THERE_ARE = 0x504, BUTTONS = 0x674, BUTTONS_MANY = 0x20, IS_OFF_AT = 0x94, IS_OFF = 1 << 22 };
    enum : uint32_t { FIRST_LIST = 0, SECOND_LIST = 7, SWITCHES = 0xe, SWITCHES_END = 0x13, ANYTHING = 0x13, THIRD_LIST = 0x15, LAST = 0x1c };
    enum : uint32_t { FOUND = 0x18, KIND = 8, LOOK = 0x30, SHOWN_KIND = 0x620, SHOWN_LOOK = 0x624 };
    uint8_t *const whole = self - WHOLE;
    const uint32_t state = in(whole, STATE);
    if (state != 1 && state != 3 && state != 4) return;
    void *const *const buttons = &in<void *>(self, BUTTONS);
    uint32_t which = 0;
    while (which < BUTTONS_MANY && buttons[which] != button) which++;
    if (which == BUTTONS_MANY || !button || in(button, IS_OFF_AT) & IS_OFF) return;
    uint32_t choices[10], changed = 0;
    memcpy(choices, self + CHOICES, sizeof choices);
    if (which < SECOND_LIST) choices[changed = 0] = which;
    else if (which < SWITCHES) choices[changed = 1] = which - SECOND_LIST;
    else if (which < SWITCHES_END) changed = which - SWITCHES + 3, choices[changed] = !choices[changed];
    else if (which >= THIRD_LIST && which <= LAST) choices[changed = 2] = which - THIRD_LIST;
    else if (which != ANYTHING) return;
    if (!of<uint8_t>(0x5d1370, choices)) return;
    void *found = tell<void *>(0x5d1d30, in<void *>(self, ALL_THERE_ARE), choices);
    if (!found) {
        if (which == ANYTHING) return;
        found = tell<void *>(0x5d24e0, in<void *>(self, ALL_THERE_ARE), 1u << changed, choices[changed], choices);
        if (!found) return;
    }
    uint8_t *const its = in<uint8_t *>(found, FOUND);
    in(whole, SHOWN_KIND) = in(its, KIND);
    whole[SHOWN_LOOK] = its[LOOK];
    of(0x4f1050, whole);
}

// ---- 0xcbea90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall place_taken(void *self, const void *name, uint8_t letter, int32_t from, int32_t many) {   // of the registers that a shader has by a letter: the first free one when none is asked for
    g_repeats_zzzzzp++;
    struct Place { Block name; uint8_t letter, unknown[3]; uint32_t from, many; };
    struct Places { uint32_t many, unknown[2]; Place *all; } *const places = *(Places **)self;
    if (!places) return;
    uint32_t at = from;
    const auto is_taken = [&] {
        for (uint32_t i = 0; i < places->many; i++) {
            const Place &its = places->all[i];
            if (its.letter == letter && at >= its.from && at < its.many + its.from) return true;
        }
        return false;
    };
    if (from < 0)
        for (at = 0; is_taken();) at++;
    else if (is_taken()) {
        const char its_letter[] = {(char)letter, 0};
        ((void(__cdecl *)(void *, const char *, const char *, uint32_t))0xcbc140)(self, "#bind finds register %s%i overlap", its_letter, at);
        return;
    }
    const Text its_name(name ? made_by(0xbcfb10, name) : of<Block>(0xbd0520, (void *)1));
    const uint32_t size = larger(1, many);
    const Text its_other(its_name.shared());
    tell(0xcbe6a0, places, places->many + 1);
    Place &its = places->all[places->many];
    places->many++;
    text_shared(its.name, its_other.block);
    its.letter = letter;
    its.from = at;
    its.many = size;
}

// ---- 0x904e30 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct CornerAt {
    int32_t x, z;
    uint32_t unknown8[2], lists[8], unknown30, more;
    int32_t which;
};
static_assert(sizeof(CornerAt) == 0x3c && offsetof(CornerAt, more) == 0x34);
CornerAt *__thiscall corner_at(uint8_t *self, int32_t x, int32_t z, int32_t *where) {   // the one there, made if there is none; all are in order by z and x, and by x and z too
    g_repeats_zzzzzp++;
    enum : uint32_t { SIZES = 4, LANDS = 0x1311650, LAND = 0x54, LAND_WIDE = 90 };
    struct Lists { CornerAt **by_z, **by_x; int32_t many, room; } &lists = in<Lists>(self, 0x10);
    int32_t first = 0;
    for (int32_t last = lists.many - 1; first <= last;) {
        const int32_t middle = (last - first) / 2 + first;
        CornerAt *const its = lists.by_z[middle];
        if (its->z == z && its->x == x) {
            if (where) *where = middle;
            return its;
        }
        if (z < its->z || (z == its->z && x < its->x)) last = middle - 1;
        else first = middle + 1;
    }
    if (where) *where = first;
    int32_t second;
    tell(0x8feda0, self, x, z, &second);
    CornerAt *const made = (CornerAt *)memory(sizeof(CornerAt));
    if (made) {
        made->x = made->z = 0;
        memset(made->unknown8, 0, offsetof(CornerAt, unknown30) - offsetof(CornerAt, unknown8));
        made->more = 0;
        made->which = -1;
    }
    made->x = x, made->z = z;
    const uint32_t sizes[2] = {in(self, SIZES), in(self, SIZES + 4)};
    if (!at<void *>(LANDS)) {
        one_of(LANDS, 0x98, 0x8d63a0);
        tell(0x8d41b0, at<void *>(LANDS), LAND_WIDE, LAND_WIDE);
    }
    uint32_t *const land = in<uint32_t *>(ready(at<uint8_t *>(LANDS)), LAND);
    tell(0x901c20, made, sizes[0], sizes[1], 1u, land[5], land[6], land[3], land[4]);
    const auto put_in = [&](CornerAt **from, CornerAt **to, int32_t place) {
        if (from != to)
            for (int32_t i = 0; i < place; i++) to[i] = from[i];
        for (int32_t i = lists.many; i > place; i--) to[i] = from[i - 1];
        to[place] = made;
    };
    if (lists.many >= lists.room) {
        const int32_t room = lists.many > 0 ? lists.many * 2 : 0x40;
        CornerAt **const by_z = lists.by_z, **const by_x = lists.by_x;
        lists.by_z = (CornerAt **)room_for_many(room * 4);
        lists.by_x = (CornerAt **)room_for_many(room * 4);
        put_in(by_z, lists.by_z, first);
        put_in(by_x, lists.by_x, second);
        freed(by_z);
        freed(by_x);
        lists.room = room;
    } else {
        put_in(lists.by_z, lists.by_z, first);
        put_in(lists.by_x, lists.by_x, second);
    }
    lists.many++;
    return made;
}

// ---- 0x855b90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lines_many_set(uint8_t *self, int32_t many) {   // how many lines each kind has: those before are let go, and new ones have room for all of its things
    g_repeats_zzzzzp++;
    struct Room { void *pool; int32_t most; uint32_t its; int32_t power, used; };   // (for a power of two)
    struct Line { Room rooms[2]; uint32_t unknown28[2]; };
    struct Kind { int32_t is_used; uint32_t unknown[3]; Line *lines; int32_t things; uint32_t unknown18[0x46]; };
    static_assert(sizeof(Line) == 0x30 && sizeof(Kind) == 0x130 && offsetof(Line, unknown28) == 0x28);
    enum : uint32_t { KINDS = 0x28, KINDS_MANY = 0x2c, MANY = 0x50, LINES = 0x130bc38 };
    if (many == in<int32_t>(self, MANY)) return;
    const auto let_go_of = [](Room &room) {
        if (room.power >= 0) tell(0x8501c0, room.pool, room.power, room.its);
    };
    for (int32_t i = 0; i < in<int32_t>(self, KINDS_MANY); i++) {
        Kind &kind = in<Kind *>(self, KINDS)[i];
        if (kind.is_used <= 0) continue;
        if (in<int32_t>(self, MANY) > 0) {
            for (int32_t k = 0; k < in<int32_t>(self, MANY); k++)
                for (Room &room : kind.lines[k].rooms) {
                    let_go_of(room);
                    room.its = 0, room.power = -1, room.used = 0;
                }
            tell(0x8552b0, (void *)LINES, in(self, MANY), kind.lines);
            kind.lines = nullptr;
        }
        if (many <= 0) continue;
        kind.lines = tell<Line *>(0x854330, (void *)LINES, many);
        for (int32_t k = 0; k < many; k++) {
            kind.lines[k].unknown28[0] = kind.lines[k].unknown28[1] = 0;
            for (int32_t j = 0; j < kind.things; j++)
                for (uint32_t which = 0; which < 2; which++) {
                    Room &room = kind.lines[k].rooms[which];
                    if (room.used >= (room.power < 0 ? 0 : 1 << room.power)) {
                        let_go_of(room);
                        room.power = larger(room.power + 1, room.most);
                        room.its = tell(0x850030, room.pool, room.power);
                    }
                    room.used++;
                }
        }
    }
    in(self, MANY) = many;
}

// ---- 0x88d460 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall looks_moved(uint8_t *thing, uint32_t to, uint32_t more) {   // each of its parts' textures given to another
    g_repeats_zzzzzp++;
    struct Look { uint32_t unknown[3], kind, how; };
    enum : uint32_t { DESIGN = 0xc, PARTS_MANY = 0x14, PARTS = 0x18, TO = 0x20, TEXTURES = 0x80, OWN = 0xa0, PLACES = 0xc0, NEVER = 2, IS_CLEAR = 0x9004, MODEL = 0, SCENERY = 3 };
    in(thing, TO) = to, in(thing, TO + 4) = more;
    const auto parts = [thing](uint32_t offset) -> uint32_t { return in(in<void *>(thing, DESIGN), offset); };
    for (int32_t i = 0; i < (int32_t)parts(PARTS_MANY); i++) {
        const auto moved = [&](int32_t k, uint32_t way) {
            uint32_t *const &places = in<uint32_t *>(thing, PLACES + i * 4);
            void **const &textures = in<void **>(thing, TEXTURES + i * 4);
            tell(0x855a20, textures[k], places[k], way);
            const uint32_t place = tell(0x854a20, textures[k], in(thing, TO), in(thing, TO + 4), way);
            places[k] = place;
        };
        const auto plain_or = [&](const Look &look, int32_t k, uint32_t way, uint32_t clear_way, bool is_model) {
            const bool is_clear = look.how & IS_CLEAR;
            if (look.kind == NEVER && (is_model || !is_clear)) return;   // (scenery's clear ones all the same)
            moved(k, is_clear ? clear_way : way == ~0u ? in<int32_t *>(thing, OWN + i * 4)[k] == -1 : way);
        };
        uint32_t *const its = in<uint32_t *>((void *)(uintptr_t)parts(PARTS), i * 4);
        if (*its == MODEL) {
            struct Model { uint32_t unknown[9]; int32_t many; const Look *const *all; };
            const auto model = [its]() -> const Model & { return *in<const Model *>(its, 8); };
            for (int32_t k = 0, many = model().many; k < many; k++) plain_or(*model().all[k], k, ~0u, 3, true);
        } else if (*its == SCENERY) {
            struct Scenery { uint32_t unknown[0xe]; int32_t more_many; const Look *const *more; uint32_t unknown40; int32_t many; const Look *const *all; };
            static_assert(offsetof(Scenery, all) == 0x48 && offsetof(Scenery, more) == 0x3c);
            const auto scenery = [its]() -> const Scenery & { return *in<const Scenery *>(its, 0x14); };
            const int32_t many = scenery().many, more_many = scenery().more_many;
            for (int32_t k = 0; k < many; k++) plain_or(*scenery().all[k], k, ~0u, 3, false);
            for (int32_t k = 0; k < more_many; k++) plain_or(*scenery().more[k], larger(many, 0) + k, 2, 4, false);
        }
    }
}

// ---- 0x6bc920 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sums_added(uint8_t *self, uint8_t *more) {   // one account to another, line by line
    g_repeats_zzzzzp++;
    enum : uint32_t { SUMS = 1, SUMS_END = 0x1b, NOT_ONE = 0x15, LINES = 0x6c, LINES_MANY = 0x70, KEPT = 0x13ce934 };
    struct Line { Block name; uint32_t sums[5]; };
    for (uint32_t i = SUMS; i < SUMS_END; i++)
        if (i != NOT_ONE) in(self, i * 4) += in(more, i * 4);
    tell(0xb329f0, at<void *>(KEPT), self);
    tell(0xb329f0, at<void *>(KEPT), more);
    for (int32_t i = 0; i < in<int32_t>(more, LINES_MANY); i++) {
        const Line &line = in<Line *>(more, LINES)[i];
        for (int32_t k = 0; k < in<int32_t>(self, LINES_MANY); k++) {
            Line &own = in<Line *>(self, LINES)[k];
            if (tell<int32_t>(0xbce970, &own, &line)) continue;
            for (uint32_t j = 0; j < 5; j++) own.sums[j] += line.sums[j];
        }
    }
}

// ---- 0x724580 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall squares_changed(uint8_t *self, uint8_t x, uint8_t z, uint8_t to_x, uint8_t to_z) {
    g_repeats_zzzzzp++;
    enum : uint32_t { WIDE = 0x54, SQUARES = 0x58, PARTS_WIDE = 0x60, MAPS = 0x68, MAPS_MANY = 0x70, STEP = 16 };
    struct Part { uint32_t unknown[6]; uint8_t is_changed, unknown19[0x33]; };
    struct Map { uint32_t unknown[5]; Part *parts; uint32_t unknown18[2]; };
    static_assert(sizeof(Part) == 0x4c && sizeof(Map) == 0x20);
    made_known(called<void *>(0x40a090));
    const auto each_square = [&](auto what) {
        for (int32_t i = z; i <= to_z; i++)
            for (int32_t k = x; k <= to_x; k++)
                if (void *const square = in<void **>(self, SQUARES)[self[WIDE] * i + k]) what(square);
    };
    each_square([self](void *square) {
        void *const *things;
        const int32_t many = tell<int32_t>(0x72f060, square, &things);
        for (int32_t i = 0; i < many; i++) tell(0x723b70, self, things[i]);
    });
    each_square([self](void *square) { tell(0x71b010, self, square); });
    for (int32_t i = 0; i < in<int32_t>(self, MAPS_MANY); i++) {
        const Map &map = in<Map *>(self, MAPS)[i];
        for (int32_t k = z / STEP; k <= to_z / STEP; k++)
            for (int32_t j = x / STEP; j <= to_x / STEP; j++) map.parts[in<int32_t>(self, PARTS_WIDE) * k + j].is_changed = 1;
    }
    tell(0x735a20, called<void *>(0x47dbd0), (uint32_t)x, (uint32_t)z, (uint32_t)to_x, (uint32_t)to_z);
}

// ---- 0x9fb600 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall followers_moved(uint8_t *self) {   // where each is that has something new to follow, each looked at once by its mark, and who listens told
    g_repeats_zzzzzp++;
    struct Way { uint32_t unknown[2], to[2]; };
    struct One {
        uint32_t at[3], unknownc, from[2], told[2], turn;
        uint32_t unknown24[4];
        uint32_t middle, unknown38[6], first, unknown54, last, unknown5c;
        void *listens;
        Way *way;
        uint32_t unknown68;
        int32_t mark;
        uint32_t unknown70[4];
        uint8_t is_there, unknown81[0xf];
    };
    static_assert(sizeof(One) == 0x90 && offsetof(One, middle) == 0x34 && offsetof(One, first) == 0x50 && offsetof(One, last) == 0x58 && offsetof(One, listens) == 0x60 && offsetof(One, mark) == 0x6c && offsetof(One, is_there) == 0x80);
    struct Group { uint32_t unknown[2], to[2]; uint8_t is_changed, unknown11[0xb]; const int32_t *all; uint32_t unknown20; int32_t many; uint32_t unknown28[7]; int32_t mark; };
    static_assert(sizeof(Group) == 0x48 && offsetof(Group, all) == 0x1c && offsetof(Group, mark) == 0x44);
    struct Numbers { int32_t *all; int32_t room, many; };
    struct All {
        uint32_t unknown[4];
        One *ones;
        uint32_t unknown14[2];
        int32_t ones_many, mark;
        Numbers placed;
        uint32_t unknown30[10];
        Group *groups;
        int32_t groups_many;
        uint32_t unknown60[2];
        int32_t groups_mark;
        Numbers changed, waiting;
        Group **others;
        uint32_t unknown88;
        int32_t others_many;
    } &all = *(All *)self;
    static_assert(offsetof(All, placed) == 0x24 && offsetof(All, groups) == 0x58 && offsetof(All, changed) == 0x6c && offsetof(All, waiting) == 0x78 && offsetof(All, others_many) == 0x8c);
    const int32_t MOST_MARKS = 0x40000000;
    const auto next_mark = [&all] {
        if (all.mark <= MOST_MARKS) {
            all.mark++;
            return;
        }
        all.mark = 1;
        for (int32_t i = 0; i < all.ones_many; i++)
            if (all.ones[i].is_there) all.ones[i].mark = 0;
    };
    const auto told = [](One &one, int32_t which, const uint32_t *to) {
        if (one.told[0] == to[0] && one.told[1] == to[1]) return;
        one.told[0] = to[0], one.told[1] = to[1];
        if (one.listens) ask(one.listens, 0, which, one.told[0], one.told[1]);
    };
    for (int32_t i = 0; i < all.changed.many; i++) {
        const Group &group = all.groups[all.changed.all[i]];
        for (int32_t k = 0; k < group.many; k++) {
            const int32_t which = group.all[k];
            One &one = all.ones[which];
            if (one.mark >= all.mark) continue;
            if (all.waiting.many >= all.waiting.room) tell(0x417c20, &all.waiting, all.waiting.many > 0 ? all.waiting.many * 2 : 0x20);
            all.waiting.all[all.waiting.many++] = which;
            one.mark = all.mark;
        }
    }
    all.changed.many = 0;
    if (all.groups_mark <= MOST_MARKS) all.groups_mark++;
    else {
        all.groups_mark = 1;
        for (int32_t i = 0; i < all.groups_many; i++) all.groups[i].mark = 0;
    }
    int32_t moved = 0;
    for (int32_t i = 0; i < all.waiting.many; i++) {
        const int32_t which = all.waiting.all[i];
        One &one = all.ones[which];
        const uint64_t from = tell<uint64_t>(0x9f91b0, self, which);
        const uint32_t low = (uint32_t)from, high = (uint32_t)(from >> 32);
        if (low == one.from[0] && high == one.from[1]) continue;
        if (one.way) tell(0x9fa210, self, one.way, which);
        one.from[0] = low, one.from[1] = high;
        one.way = tell<Way *>(0x9fa0e0, self, low, high, which);
        all.waiting.all[moved++] = which;
    }
    all.waiting.many = 0;
    next_mark();
    for (int32_t i = 0; i < all.others_many; i++) {
        Group &group = *all.others[i];
        if (!group.is_changed) continue;
        for (int32_t k = 0; k < group.many; k++) {
            const int32_t which = group.all[k];
            One &one = all.ones[which];
            told(one, which, group.to);
            one.mark = all.mark;
        }
        group.is_changed = 0;
    }
    for (int32_t i = 0; i < moved; i++) {
        const int32_t which = all.waiting.all[i];
        One &one = all.ones[which];
        if (one.mark < all.mark) told(one, which, one.way->to);
    }
    next_mark();
    for (int32_t i = 0; i < all.placed.many; i++) {
        One &one = all.ones[all.placed.all[i]];
        const uint32_t ends[3] = {one.first, one.middle, one.last};
        uint32_t place[3];
        const uint32_t *const to = tell<const uint32_t *>(0x9f8d80, self, place, ends, one.from[0], one.from[1], (uint32_t)(uint8_t)one.turn);
        for (uint32_t k = 0; k < 3; k++) one.at[k] = to[k];
    }
}

// ---- 0x42d4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall area_most_used(uint8_t *self, uint32_t which) {   // what most squares of an area have, of either kind that is asked for; told when it is another
    g_repeats_zzzzzp++;
    struct Area { uint8_t unknown, how, most[2], from[2], to[2]; void (__fastcall *changed)(uint32_t, uint32_t); uint32_t with; } &area = (*(Area **)self)[which];
    struct Square { uint8_t unknown[0x10], has[2], unknown12[6]; };
    struct Counts { int32_t *all; int32_t room; };
    static_assert(sizeof(Area) == 0x10 && sizeof(Square) == 0x18);
    enum : uint32_t { LAND = 0x54, SQUARES = 0x24, COUNTS = 0x1103be8, KINDS = 0x1311618 };   // (of each kind, so many)
    uint8_t *const land = in<uint8_t *>(ready(called<uint8_t *>(0x40a090)), LAND);
    const auto within = [land](uint8_t at, uint32_t way) { return lesser(at, (uint8_t)(land[4 + way] - 1)); };
    const int32_t x = within(area.from[0], 0), z = within(area.from[1], 1), to_x = within(area.to[0], 0), to_z = within(area.to[1], 1);
    Counts *const counts = &at<Counts>(COUNTS);
    const int32_t many[2] = {at<int32_t>(KINDS), at<int32_t>(KINDS + 8)};
    for (uint32_t kind = 0; kind < 2; kind++) {
        if (counts[kind].room < many[kind]) tell(0x417c20, &counts[kind], many[kind]);
        for (int32_t i = 0; i < many[kind]; i++) counts[kind].all[i] = 0;
    }
    for (int32_t i = z; i <= to_z; i++)
        for (int32_t k = x; k <= to_x; k++) {
            const Square &square = in<const Square *>(land, SQUARES)[land[4] * i + k];
            for (uint32_t kind = 0; kind < 2; kind++) counts[kind].all[square.has[kind]]++;
        }
    bool is_another = false;
    for (uint32_t kind = 0; kind < 2; kind++) {
        if (!(area.how >> kind & 1)) continue;
        uint8_t most = 0;
        int32_t its = counts[kind].all[0];
        for (int32_t i = 1; i < many[kind]; i++)
            if (counts[kind].all[i] > its) most = (uint8_t)i, its = counts[kind].all[i];
        if (area.most[kind] != most) is_another = true;
        area.most[kind] = most;
    }
    if (is_another && area.changed) area.changed(which, area.with);
}

// ---- 0xcbd5e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall name_dropped(uint8_t *self, const Block *name) {   // out of a table of names by their hash, with what it stands for
    g_repeats_zzzzzp++;
    struct Names { uint32_t unknown, rows, many; uint32_t *firsts; Block *names, *values; } &all = *(Names *)self;
    uint32_t row = tell(0xcbbb00, self, name) % all.rows;
    const uint32_t end = all.firsts[row + 1];
    for (uint32_t i = all.firsts[row]; i < end; i++) {
        if (tell(0xbcf040, (void *)name, &all.names[i])) continue;
        all.many--;
        for (; i < all.many; i++) {
            text_shared(all.names[i], all.names[i + 1]);
            text_shared(all.values[i], all.values[i + 1]);
        }
        for (uint32_t k = 0; k < 2; k++) {
            const Text none(of<Block>(0xbd0520, (void *)1));
            text_shared((k ? all.values : all.names)[i], none.block);
        }
        for (row++; row <= all.rows; row++) all.firsts[row]--;   // (once: a second one of the name finds none left)
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcedf80[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x0c, 0x39, 0x46, 0x08};
REWRITE("RepeatsZZZZZP::CopyMade", 0xcedf80, first_0xcedf80, (&copy_made), &g_repeats_zzzzzp);
static const uint8_t first_0xcecee0[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x14, 0xf6, 0xff, 0xff, 0x8b, 0x4c};
REWRITE("RepeatsZZZZZP::CopyListed", 0xcecee0, first_0xcecee0, (&copy_listed), &g_repeats_zzzzzp);
static const uint8_t first_0xcec9b0[] = {0x83, 0xec, 0x38, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x4c, 0x85, 0xc0, 0x0f, 0x8e, 0x70};
REWRITE("RepeatsZZZZZP::CopiesDrawnPaged", 0xcec9b0, first_0xcec9b0, (&copies_drawn_paged), &g_repeats_zzzzzp);
static const uint8_t first_0xced240[] = {0x6a, 0xff, 0x68, 0xe4, 0x76, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZP::CopyPoolEnded", 0xced240, first_0xced240, (&copy_pool_ended), &g_repeats_zzzzzp);
static const uint8_t first_0xbe7e00[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x20, 0x85, 0xc0};
REWRITE("RepeatsZZZZZP::BranchAdded", 0xbe7e00, first_0xbe7e00, (&branch_added), &g_repeats_zzzzzp);
static const uint8_t first_0x80e650[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x24, 0x84, 0xc0, 0x57, 0x8b, 0x7c, 0x24};
REWRITE("RepeatsZZZZZP::RoomFound", 0x80e650, first_0x80e650, (&room_found), &g_repeats_zzzzzp);
static const uint8_t first_0x853800[] = {0x8b, 0x54, 0x24, 0x04, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZP::LookSet", 0x853800, first_0x853800, (&look_set), &g_repeats_zzzzzp);
static const uint8_t first_0xcbdd20[] = {0x8b, 0x54, 0x24, 0x04, 0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8d, 0x72, 0xfe, 0x83};
REWRITE("RepeatsZZZZZP::ConditionRead", 0xcbdd20, first_0xcbdd20, (&condition_read), &g_repeats_zzzzzp);
static const uint8_t first_0xbfbee0[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x8b, 0x46, 0x14, 0x8b, 0x80};
REWRITE("RepeatsZZZZZP::SurfacesLookedAt", 0xbfbee0, first_0xbfbee0, (&surfaces_looked_at), &g_repeats_zzzzzp);
static const uint8_t first_0xc53340[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x10, 0xc1, 0xe8, 0x0d, 0xa8, 0x01};
REWRITE("RepeatsZZZZZP::ReadAsked", 0xc53340, first_0xc53340, (&read_asked), &g_repeats_zzzzzp);
static const uint8_t first_0xcb2c60[] = {0x83, 0xec, 0x18, 0x53, 0x57, 0x8b, 0xd9, 0xe8, 0xf4, 0xf9, 0xff, 0xff, 0x8b, 0x7c};
REWRITE("RepeatsZZZZZP::ShadersRead", 0xcb2c60, first_0xcb2c60, (&shaders_read), &g_repeats_zzzzzp);
static const uint8_t first_0x8699c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZP::EffectBegun", 0x8699c0, first_0x8699c0, (&effect_begun), &g_repeats_zzzzzp);
static const uint8_t first_0xa06b10[] = {0x83, 0xec, 0x24, 0x56, 0x57, 0x8b, 0xf9, 0xe8, 0x34, 0xac, 0xe3, 0xff, 0x8a, 0x44};
REWRITE("RepeatsZZZZZP::PlanShown", 0xa06b10, first_0xa06b10, (&plan_shown), &g_repeats_zzzzzp);
static const uint8_t first_0x4f3f40[] = {0x83, 0xec, 0x2c, 0x55, 0x8b, 0xe9, 0x8d, 0x85, 0x2c, 0xff, 0xff, 0xff, 0x89, 0x44};
REWRITE("RepeatsZZZZZP::ChoicePressed", 0x4f3f40, first_0x4f3f40, (&choice_pressed), &g_repeats_zzzzzp);
static const uint8_t first_0xcbea90[] = {0x6a, 0xff, 0x68, 0xab, 0x65, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZP::PlaceTaken", 0xcbea90, first_0xcbea90, (&place_taken), &g_repeats_zzzzzp);
static const uint8_t first_0x904e30[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xeb, 0x8e, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZP::CornerAt", 0x904e30, first_0x904e30, (&corner_at), &g_repeats_zzzzzp);
static const uint8_t first_0x855b90[] = {0x83, 0xec, 0x10, 0x8b, 0x44, 0x24, 0x14, 0x56, 0x8b, 0xf1, 0x3b, 0x46, 0x50, 0x89};
REWRITE("RepeatsZZZZZP::LinesManySet", 0x855b90, first_0x855b90, (&lines_many_set), &g_repeats_zzzzzp);
static const uint8_t first_0x88d460[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x10, 0x8b, 0x4c, 0x24, 0x14, 0x53, 0x8b, 0x5c};
REWRITE("RepeatsZZZZZP::LooksMoved", 0x88d460, first_0x88d460, (&looks_moved), &g_repeats_zzzzzp);
static const uint8_t first_0x6bc920[] = {0x83, 0xec, 0x0c, 0x53, 0x8b, 0x5c, 0x24, 0x14, 0x8b, 0x43, 0x04, 0x55, 0x56, 0x8b};
REWRITE("RepeatsZZZZZP::SumsAdded", 0x6bc920, first_0x6bc920, (&sums_added), &g_repeats_zzzzzp);
static const uint8_t first_0x724580[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x02, 0x5b, 0xce, 0xff};
REWRITE("RepeatsZZZZZP::SquaresChanged", 0x724580, first_0x724580, (&squares_changed), &g_repeats_zzzzzp);
static const uint8_t first_0x9fb600[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZP::FollowersMoved", 0x9fb600, first_0x9fb600, (&followers_moved), &g_repeats_zzzzzp);
static const uint8_t first_0x42d4e0[] = {0x83, 0xec, 0x14, 0x8b, 0x11, 0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x24, 0xc1, 0xe7};
REWRITE("RepeatsZZZZZP::AreaMostUsed", 0x42d4e0, first_0x42d4e0, (&area_most_used), &g_repeats_zzzzzp);
static const uint8_t first_0xcbd5e0[] = {0x6a, 0xff, 0x68, 0xd0, 0x63, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZP::NameDropped", 0xcbd5e0, first_0xcbd5e0, (&name_dropped), &g_repeats_zzzzzp);
