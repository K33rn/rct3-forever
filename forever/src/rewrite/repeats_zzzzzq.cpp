// More of the kind before: what is written to a park file with its sum and what is read back, a glow drawn at its sizes, quads drawn, things ended with all they
// have, paths joined, a panel's buttons set, a tree of threes when a branch is gone, walls between squares, who goes with whom, buildings kept by number, rows made anew.
#include "drawn_together.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include "saved.h"

namespace {

volatile long g_repeats_zzzzzq;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
int32_t lesser(int32_t a, int32_t b) { return a < b ? a : b; }
int32_t larger(int32_t a, int32_t b) { return a > b ? a : b; }
uint32_t shape_of(uint32_t kind, void *corners, void *triangles, uint32_t many, uint32_t least, uint32_t most, uint32_t first = 0, uint32_t before = 0) {
    return ((uint32_t(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(kind, corners, triangles, many, least, most, first, before, 0, 0);
}
void counted_less(void *thing) {   // (its first function ends it)
    if (!--in<uint16_t>(thing, 4)) ask(thing, 0, 1u);
}
void each_ended(void *all, uint32_t size, uint32_t before, uint32_t end) {   // (how many they are is kept before them)
    if (!all) return;
    uint32_t *const room = (uint32_t *)((uint8_t *)all - before);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, end);
    freed(room);
}
template <class F> void list_emptied(Node **head, F ended) {   // each taken out, what it has ended, then itself
    while (Node *const node = *head) {
        if (!node->next) break;
        unlink(node);
        ended((uint8_t *)node->value);
        destroyed(node);
    }
}
void put_first(void *link, Node *head) {
    Node *const its = (Node *)link;
    its->next = head->next;
    head->next->prev = its;
    its->prev = head;
    head->next = its;
}

// What a park is written to: each byte is a part of the file's sum, by a key that it changes.
struct Written {
    uint8_t *file;
    void put(const void *what, int32_t size) const {
        enum : uint32_t { SUM = 0x10, KEY = 0x14 };
        tell(0xbe4060, file, what, size);
        for (int32_t i = 0; i < size; i++) {
            uint16_t &key = in<uint16_t>(file, KEY);
            const uint8_t hidden = ((const uint8_t *)what)[i] ^ key >> 8;
            in(file, SUM) += hidden;
            key = (uint16_t)(0x58bf - (hidden + key) * 0x3193);
        }
    }
    void number(uint32_t its) const { put(&its, 4); }
    void name(const char *letters) const {
        const uint16_t many = (uint16_t)strlen(letters);
        put(&many, 2);
        if (many) put(letters, many);
    }
};

// ---- 0x45b690 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall numbers_written(uint8_t *self, uint8_t *of_what, uint8_t *file) {
    g_repeats_zzzzzq++;
    enum : uint32_t { SIZE = 8, WHERE = 0x28 };
    struct Numbers { uint32_t unknown; const uint32_t *all; int32_t many; uint32_t more[2]; };
    const Numbers &its = *(const Numbers *)(of_what + in(self, WHERE));
    const Written to = {file};
    to.number(ask(self, SIZE, of_what) - 4);
    to.number(~0u);
    to.put(&its.more[0], 4);
    to.put(&its.more[1], 4);
    const int32_t many = its.many;
    to.number(many);
    for (int32_t i = 0; i < many; i++) to.put(&its.all[i], 4);
}

// ---- 0x808910 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Section { uint8_t unknown[0xc]; Section *const *all; uint32_t unknown10[2]; int32_t many; const char *kind, *name; uint32_t value; };
static_assert(offsetof(Section, many) == 0x18 && offsetof(Section, value) == 0x24);
void __thiscall section_written(const Section *self, uint8_t *file) {   // and all that are in it
    g_repeats_zzzzzq++;
    const Written to = {file};
    const int32_t many = self->many;
    to.name(self->kind);
    to.name(self->name);
    to.put(&self->value, 4);
    to.number(many);
    for (int32_t i = 0; i < self->many; i++) section_written(self->all[i], file);
}

// ---- 0x470b20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall numbered_read(uint8_t *self, uint8_t *of_what, Saved *from, uint32_t) {   // sixes, each kept in the object's own tree under itself
    g_repeats_zzzzzq++;
    enum : uint32_t { ABOUT = 4, WHERE = 0x28 };
    struct Six { uint32_t all[6]; };
    void *const tree = in<void *>(of_what, in(in<void *>(self, ABOUT), WHERE));
    from->next<uint32_t>();   // (its size)
    const int32_t many = from->next<int32_t>();
    for (int32_t i = 0; i < many; i++) {
        Six read;
        for (uint32_t &one : read.all) one = from->next<uint32_t>();
        Six *const its = (Six *)memory(sizeof(Six));
        if (its) *its = read;
        tell(0xbe8230, tree, its, its);
    }
}

// ---- 0x806610 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct ParkNote {
    uint32_t first, second;
    int32_t text_length, name_length;
    char text[0x170], name[0x80];
};
static_assert(offsetof(ParkNote, name) == 0x180);
void __fastcall note_read(Saved *from, ParkNote *to) {   // letters past the room there is are passed over
    g_repeats_zzzzzq++;
    const auto read = [from](char *letters, int32_t most, int32_t &length) {
        const int32_t many = from->next<uint16_t>(), kept = lesser(many, most);
        from->read(letters, kept);
        from->at += many - kept;
        letters[kept] = 0;
        length = kept;
    };
    read(to->text, sizeof(to->text) - 2, to->text_length);
    read(to->name, sizeof(to->name) - 2, to->name_length);
    from->read(&to->first, 4);
    from->read(&to->second, 4);
}

// ---- 0x8f7500 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall levels_made(uint32_t *self) {   // each smaller than the one before, its triangles made from both and all put together
    g_repeats_zzzzzq++;
    struct Level { int32_t corners, more_corners, sides, more_sides; uint32_t points, lines, unknown[6]; };
    struct Levels { const void *from; int32_t many; Level *all; uint32_t unknown[3], how; } &its = *(Levels *)self;
    struct Entry { float at[3], far_off; };
    static_assert(sizeof(Level) == 0x30 && offsetof(Levels, how) == 0x18);
    const auto entries = [](int32_t many) {   // (none found yet)
        Entry *const all = (Entry *)room_for_many(many * sizeof(Entry));
        if (all)
            for (int32_t i = 0; i < many; i++) all[i].far_off = FLT_MAX;
        return all;
    };
    tell(0x8f47f0, its.all, its.from);
    float size = 0.98f;
    for (int32_t i = 1; i < its.many; i++) {
        tell(0x8eef10, &its.all[i], its.all[i - 1].points, size);
        size = kept((Exact)size * 0.9f);
    }
    of(0x8f4b50, self);
    Entry **const corners = (Entry **)room_for_many(its.many * 4), **const sides = (Entry **)room_for_many(its.many * 4);
    for (int32_t i = 0; i < its.many; i++) {
        corners[i] = entries((its.all[i].corners + its.all[i].more_corners) * 2);
        sides[i] = entries((its.all[i].sides + its.all[i].more_sides) * 2);
    }
    tell(0x8ef1e0, its.all, its.how, corners[0], sides[0]);
    for (int32_t i = 1; i < its.many; i++) tell(0x8efd20, &its.all[i], its.all[i - 1].lines, corners[i], sides[i]);
    tell(0x8f28b0, self, corners, sides);
    for (int32_t i = 0; i < its.many; i++) freed(corners[i]), freed(sides[i]);
    freed(corners);
    freed(sides);
    of(0x8f33f0, self);
    of(0x8f4df0, self);
    of(0x8f3b90, self);
}

// ---- 0x9e13b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall quads_drawn(uint8_t *self) {
    g_repeats_zzzzzq++;
    enum : uint32_t { MANY = 0x48, ALL = 0x4c, CORNERS_LIKE = 0x1201, LISTS = 3, DRAWN = 0x44, LET_GO = 4 };
    struct Quad { uint32_t left, top, right, bottom, colour, place[4][3]; };
    struct Corner { uint32_t place[3], colour, across, down; };
    static_assert(sizeof(Quad) == 0x44);
    const auto many = [self]() { return in<int32_t>(self, MANY); };
    const uint32_t corners_many = many() * 4, indices = many() * 6;
    if (many() <= 0) return;
    Buffer corners = {((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(corners_many, CORNERS_LIKE, 3), corners_many};
    const bool are_corners = corners.filled<Corner>([&](Corner *to) {
        for (int32_t i = 0; i < many(); i++) {
            const Quad &its = in<const Quad *>(self, ALL)[i];
            for (uint32_t k = 0; k < 4; k++, to++) {
                memcpy(to->place, its.place[k], sizeof to->place);
                to->colour = its.colour;
                to->across = k & 1 ? its.right : its.left;
                to->down = k & 2 ? its.bottom : its.top;
            }
        }
    });
    Buffer triangles = {((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(indices, LISTS), indices};
    const bool are_indices = triangles.filled<uint16_t>([&](uint16_t *to) {
        static const uint8_t ORDER[] = {0, 1, 2, 2, 1, 3};
        for (int32_t i = 0; i < many(); i++)
            for (const uint8_t corner : ORDER) *to++ = (uint16_t)(i * 4 + corner);
    });
    if (are_corners && are_indices) {
        void *const shape = (void *)(uintptr_t)shape_of(LISTS, corners.its, triangles.its, indices, 0, corners_many);
        ask(at<void *>(DEVICE), DRAWN, shape);
        if (!--in<uint16_t>(shape, 4)) ask(shape, LET_GO);
    }
    corners.released();
    triangles.released();
}

// ---- 0x785f70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shown_parts_ended(uint8_t *self) {
    g_repeats_zzzzzq++;
    enum : uint32_t { MANY = 7, REFERENCES = 0x5c, REFERENCE_SIZE = 0x14, THINGS = 0xe8, LIST = 0x44, FIRST = 0x104, SECOND = 0x120, KIND = 4, ITS_SOUND = 0x10 };
    in(self, 0) = 0xf6d988, in(self, 4) = 0xf6d984;
    for (uint32_t i = 0; i < MANY; i++) {
        if (void *const object = in<void *>(in<void *>(self, REFERENCES + 4 + i * REFERENCE_SIZE), 0xc)) ask(object, KIND);
        void *&its = in<void *>(self, THINGS + i * 4);
        if (its && ask(its, ITS_SOUND)) of(0xa28ce0, (void *)(uintptr_t)ask(its, ITS_SOUND));
        deleted(its);
    }
    for (Node *node; (node = in<Node *>(self, LIST)) && node->next; destroyed(node)) {
        unlink(node);
        ((Reference *)node->value)->let_go();
        if (node->value) {
            reference_ended((uint32_t *)node->value);
            destroyed(node->value);
        }
    }
    reference_ended((uint32_t *)(self + SECOND));
    reference_ended((uint32_t *)(self + FIRST));
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + REFERENCES, REFERENCE_SIZE, MANY, 0x40f730);
    of(0x800940, self);
}

// ---- 0xaa03d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall path_joined(void *self, uint8_t *to, uint8_t *path) {   // with those at its four sides, and above them too when it goes up
    g_repeats_zzzzzq++;
    enum : uint32_t { ACROSS = 0x128, DOWN = 0x12c, SLOPE = 0x120, OF_WHAT = 0x13c, UP = 2, TURNED_BY = 2 };
    if (in<uint8_t *>(path, OF_WHAT) == to) return;
    tell(0xaae8d0, path, to);
    const int32_t x = in<int32_t>(path, ACROSS), z = in<int32_t>(path, DOWN);
    static const struct { int8_t way, x, z; } SIDES[] = {{4, 1, 0}, {1, -1, 0}, {2, 0, 1}, {8, 0, -1}};
    const auto joined_at = [&](uint32_t is_high) {
        for (const auto &side : SIDES) {
            uint32_t its = 0, unused = 0;
            if (!tell<uint8_t>(0xab0520, path, (uint32_t)side.way, is_high, &its, &unused)) continue;
            const uint32_t facing = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(side.way, TURNED_BY);
            tell(0xaa02d0, self, to, x + side.x, z + side.z, facing, its);
        }
    };
    joined_at(0);
    if (in(path, SLOPE) == UP) joined_at(1);
}

// ---- 0x4f5060 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall panel_set(uint8_t *self) {   // every button as what is chosen has it
    g_repeats_zzzzzq++;
    enum : uint32_t { LET_BE = 0x4f3b90, SHOWN = 0x4f3ad0, SET = 0x4f0c70, SET_TO = 0x4f0e80, ALLOWED = 0x5d8, ARE_ON = 0x5f0, SPEED = 0x80c, CHOICE = 0x810, WAY = 0x144, LIST = 0x7c8, WANTED = 0x5dc, MORE = 0x5e0, PLACE = 0x5e4 };
    enum : uint32_t { ON, OFF, NOT_ALLOWED };
    static const struct { uint32_t row; int32_t many; } ROWS[] = {{1, 7}, {2, 7}, {4, 8}};
    static const uint32_t HOW[] = {SHOWN, LET_BE};
    for (const uint32_t how : HOW)
        for (const auto &row : ROWS)
            for (int32_t i = 0; i < row.many; i++) tell(how, self, row.row, i);
    for (uint32_t i = 0; i < 5; i++) {
        const bool is_allowed = in<uint8_t *>(self, ALLOWED)[0x20 + i] != 0;
        tell(SET, self, 0xe + i, !is_allowed ? NOT_ALLOWED : in(self, ARE_ON + i * 4) != 1 ? OFF : ON);
    }
    static const uint8_t SPEEDS[] = {0, 1, 2, 1, 3};
    const uint32_t speed = in(self, SPEED);
    tell(SET_TO, self, 0x13u, speed < sizeof SPEEDS ? SPEEDS[speed] : 0u);
    tell(SET_TO, self, 0x14u, in(self, CHOICE));
    tell(SET, self, 0x1du, in(self, WAY) == 3 ? 0u : 2u);
    tell(SET, self, 0x1eu, in(self, WAY) - 1 < 4 ? 0u : 2u);
    each_value(in<Node *>(self, LIST), [self](uint8_t *its) {
        const uint32_t wanted = in(self, WANTED);
        const bool is_it = wanted && tell<uint8_t>(0x5890f0, its, wanted, in(self, MORE), self + PLACE);
        tell(0x589420, its, (uint32_t)is_it);
    });
}

// ---- 0xbe7b00 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct TreeNode {   // two or three branches, each by the least of what is under it
    struct Branch { uint32_t key, value; TreeNode *its; };
    struct Tree { uint32_t unknown[2]; void *rooms; } *tree;
    TreeNode *above;
    Branch all[3];
};
static_assert(sizeof(TreeNode) == 0x2c);
void __thiscall branch_lost(TreeNode *self, TreeNode *its) {   // one under it has only one left: it takes one from beside it, or goes into that
    g_repeats_zzzzzq++;
    TreeNode::Branch(&all)[3] = self->all;
    const auto known_above = [](TreeNode *above, const TreeNode::Branch &branch) { if (branch.its) branch.its->above = above; };
    const auto least_of = [](TreeNode::Branch &to, const TreeNode *node) { to.key = node->all[0].key, to.value = node->all[0].value; };
    const auto ended = [self](TreeNode *node) {
        enum : uint32_t { ROOM_FREED = 8 };
        if (void *const rooms = self->tree->rooms) ask(rooms, ROOM_FREED, node);
        else destroyed(node);
    };
    if (all[0].its == its) {
        TreeNode *const next = all[1].its;
        if (next->all[2].key) {
            its->all[1] = next->all[0];
            known_above(its, its->all[1]);
            next->all[0] = next->all[1], next->all[1] = next->all[2], next->all[2] = {};
            least_of(all[1], next);
            return;
        }
        its->all[1] = next->all[0], its->all[2] = next->all[1];
        known_above(its, its->all[1]);
        known_above(its, its->all[2]);
        ended(next);
        all[1] = all[2], all[2] = {};
        of(0xbe7db0, self);
        return;
    }
    const bool is_second = all[1].its == its;
    TreeNode *const before = all[is_second ? 0 : 1].its;
    TreeNode::Branch &branch = all[is_second ? 1 : 2];
    if (before->all[2].key) {
        its->all[1] = its->all[0], its->all[0] = before->all[2];
        known_above(its, its->all[0]);
        before->all[2] = {};
        least_of(branch, its);
        return;
    }
    before->all[2] = its->all[0];
    known_above(before, before->all[2]);
    if (is_second) all[1] = all[2];
    all[2] = {};
    ended(its);
    if (is_second) of(0xbe7db0, self);
}

// ---- 0x7b8e10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall weather_ended(uint8_t *self) {
    g_repeats_zzzzzq++;
    enum : uint32_t { WAITING = 0x1c, HELD = 0x18, KEPT = 0x1309e20, KEPT_TOO = 0x1306cd0, ROOMS = 0x4c, SKY = 0x48, SIX = 0x98 };
    static const uint32_t TABLES[][2] = {{0, 0xf718b8}, {4, 0xf718b0}, {0x10, 0xf718a4}};
    const auto each_deleted = [self](const uint8_t(&all)[6]) { for (const uint8_t one : all) deleted(in<void *>(self, one)); };
    tables_set(self, TABLES);
    static const uint8_t FIRST[] = {0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c};
    each_deleted(FIRST);
    struct Waiting { void **all; int32_t end; uint32_t unknown[2]; int32_t begin, unknown14; int32_t from, to; } &waiting = *(Waiting *)(self + WAITING);
    static_assert(offsetof(Waiting, begin) == 0x10 && offsetof(Waiting, from) == 0x18);
    if (waiting.end != waiting.begin)
        for (void **its = waiting.all + waiting.from; its < waiting.all + waiting.to; its++) deleted(*its);
    if (void *const rooms = in<void *>(self, ROOMS)) {
        each_ended(in<void *>(rooms, 8), 0x1c, 4, 0x7b2ab0);
        destroyed(rooms);
    }
    deleted(in<void *>(self, SKY));
    if (void *const held = in<void *>(self, HELD)) {
        of(0x7b4f10, held);
        destroyed(held);
    }
    if (void *const kept_one = at<void *>(KEPT)) {
        of(0x7e7410, kept_one);
        destroyed(kept_one);
        at(KEPT) = 0;
    }
    at(KEPT_TOO) = 0;
    static const uint8_t SECOND[] = {0x78, 0x7c, 0x80, 0x84, 0x8c, 0x88};
    each_deleted(SECOND);
    deleted(in<void *>(self, 0x90));
    deleted(in<void *>(self, 0x94));
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + SIX, 0xc, 6, 0x7b4e80);
    of(0x478360, self + WAITING);
    of(0x8fb110, self + 0x10);
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x8ff1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall wall_put(uint8_t *self, int32_t x, int32_t z, uint32_t is_across, uint8_t is_there) {   // between two squares, or taken away
    g_repeats_zzzzzq++;
    struct Wall { uint32_t unknown[3]; void *before, *after; int32_t length, height; };
    struct Square {
        uint32_t unknown0[2], walled;
        uint8_t *ground;
        Wall *wall[4];
    };
    enum : uint32_t { GROUND_WALLED = 0x20, WALLS = 0x30, WALLS_MANY = 0x34, ALL_LENGTH = 0x133a028, ALL_HEIGHT = 0x133a02c };
    const auto square_at = [self](int32_t x, int32_t z) { return tell<Square *>(0x8fed20, self, x, z, 0u); };
    const auto walled = [](Square *its, uint32_t side, bool is_there) {
        const auto set = [side, is_there](uint32_t &sides) { sides = is_there ? sides | 1u << side : sides & ~(1u << side); };
        set(its->walled);
        if (its->ground) set(in(its->ground, GROUND_WALLED));
    };
    const bool across = (uint8_t)is_across != 0;
    const uint32_t side = across ? 2 : 1, other_side = across ? 3 : 0, way = across ? is_across : 0;
    Square *const first = square_at(x, z), *const second = across ? square_at(x, z + 1) : square_at(x + 1, z);
    if (is_there) {
        if (!first || !second) return;
        walled(first, side, true);
        walled(second, other_side, true);
        Wall *const wall = tell<Wall *>(0x8fee20, self, x, z, way, 0u);
        wall->before = first, wall->after = second;
        of(0x8fda10, wall);
        first->wall[side] = wall;
        second->wall[other_side] = wall;
        return;
    }
    const auto gone = [&](Square *its, uint32_t side) {
        if (!its) return;
        walled(its, side, false);
        its->wall[side] = nullptr;
    };
    gone(first, side);
    gone(second, other_side);
    int32_t which;
    Wall *const wall = tell<Wall *>(0x8fef80, self, x, z, way, &which);
    if (!wall) return;
    int32_t &many = in<int32_t>(self, WALLS_MANY);
    for (int32_t i = which; i < many - 1; i++) in<Wall **>(self, WALLS)[i] = in<Wall **>(self, WALLS)[i + 1];
    many--;
    at<int32_t>(ALL_LENGTH) -= wall->length;
    at<int32_t>(ALL_HEIGHT) -= wall->height;
    destroyed(wall);
}

// ---- 0x7223a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall goes_with(void *self, uint8_t *who, void *whose, uint32_t is_first) {   // the first of another's things that this one goes with
    g_repeats_zzzzzq++;
    enum : uint32_t { ITS_WAY = 0x8b, KIND = 0x30, TAKEN = 0xd0, NUMBER = 0xa4, KINDS = 6, NEITHER = 3 };
    enum : uint8_t { AS_PIECE, AS_OTHER, AS_LIKE };
    // which function says it for each two kinds; the second kind first when it is the lower, or is NEITHER
    static const uint32_t SAYS[KINDS][KINDS] = {
        {0, 0x71d0a0, 0x71d0f0, 0x71ea30, 0x71d140, 0x71d190},
        {0x71d0a0, 0x71d1e0, 0x71d250, 0x71ea70, 0x71d520, 0x71d590},
        {0x71d0f0, 0x71d250, 0x71d2c0, 0x71eae0, 0x71d670, 0x71d600},
        {},
        {0x71d140, 0x71d520, 0x71d670, 0x71eb50, 0x71d330, 0x71d3d0},
        {0x71d190, 0x71d590, 0x71d600, 0x71ebc0, 0x71d3d0, 0x71d480},
    };
    if (!whose) return nullptr;
    const uint32_t is_second = (uint8_t)is_first ^ 1;
    const auto like = [&](uint8_t *other) {
        if (other[TAKEN] != is_second && other[TAKEN + 1] != is_second) return false;
        const uint32_t kind = ask(who, KIND);
        if (kind >= KINDS || kind == NEITHER) return false;
        const uint32_t its = ask(other, KIND);
        if (its >= KINDS) return false;
        const uint32_t says = SAYS[kind][its];
        if (!says) return in(who, NUMBER) == in(other, NUMBER);
        const bool is_turned = its < kind || its == NEITHER, is_long = its >= 4 && kind >= 4;
        uint8_t *const one = is_turned ? other : who, *const two = is_turned ? who : other;
        const uint32_t how = is_turned ? is_second : is_first;
        return (is_long ? tell<uint8_t>(says, self, one, two, how, 1u) : tell<uint8_t>(says, self, one, two, how)) != 0;
    };
    uint8_t **all;
    const int32_t many = tell<int32_t>(0x72f060, whose, &all);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const its = all[i];
        switch (its[ITS_WAY]) {
        case AS_PIECE:
            if (tell<uint8_t>(0x720f70, self, its, who, is_second)) return its;
            break;
        case AS_OTHER: {
            uint8_t *const other = part_in(its, 0x130638c);
            if (tell<uint8_t>(0x71e6c0, self, who, other, is_first)) return other;
            break;
        }
        case AS_LIKE: {
            uint8_t *const other = part_in(its, 0x13063a0);
            if (like(other)) return other;
            break;
        }
        }
    }
    return nullptr;
}

// ---- 0xac2100 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { int32_t left, top, right, bottom; uint32_t unknown[2]; };
void __thiscall edges_changed(uint8_t *self, void *by, const Area *area, uint8_t is_plain) {   // the squares along an area's sides told, and the area drawn anew
    g_repeats_zzzzzq++;
    enum : uint32_t { SIDES = 0x18, MORE = 0x20, LIKE = 0x24, ITS_BITS = 0xc, RAISED = 0x200, LOWERED = 0x400, WAY_RAISED = 0x10, WAY_LOWERED = 0x100 };
    struct Ground {
        uint8_t unknown[0x4c];
        int32_t left, top, right, bottom;
        uint8_t *squares;
        uint32_t unknown60;
        Area changed;
    } &ground = *(Ground *)self;
    static_assert(offsetof(Ground, squares) == 0x5c && offsetof(Ground, changed) == 0x64);
    const Area its = *area;
    const uint32_t sides = in((void *)area, SIDES);
    tell(0xac1b00, self, its.left, its.top, its.right, its.bottom);
    uint32_t how = 0;
    if (is_plain) how = 1;
    else if (void *const like = in<void *>((void *)area, LIKE)) how = (in(like, ITS_BITS) & RAISED ? WAY_RAISED : 0) | (in(like, ITS_BITS) & LOWERED ? WAY_LOWERED : 0);
    const uint32_t more = in((void *)area, MORE);
    const auto told = [&](int32_t x, int32_t z, uint32_t way) {
        const bool is_in = x >= ground.left && x <= ground.right && z >= ground.top && z <= ground.bottom;
        uint8_t *const square = is_in ? ground.squares + ((ground.right - ground.left + 1) * (z - ground.top) - ground.left + x) * 0x58 : nullptr;
        tell(0xabea00, square, by, way, more);
    };
    if (sides & 8)
        for (int32_t x = its.left; x <= its.right; x++) told(x, its.top, how << 3);
    if (sides & 2)
        for (int32_t x = its.left; x <= its.right; x++) told(x, its.bottom, how << 1);
    if (sides & 1)
        for (int32_t z = its.top; z <= its.bottom; z++) told(its.left, z, how);
    if (sides & 4)
        for (int32_t z = its.top; z <= its.bottom; z++) told(its.right, z, how << 2);
    Area &changed = ground.changed;
    changed.left = lesser(changed.left, its.left);
    changed.top = lesser(changed.top, its.top);
    changed.right = larger(changed.right, its.right);
    changed.bottom = larger(changed.bottom, its.bottom);
    if (void *const room = memory(0x60)) tell(0xaa0eb0, room, 0u, by, self, its);
}

// ---- 0x40c980 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall models_ended(uint8_t *self) {
    g_repeats_zzzzzq++;
    enum : uint32_t { MODELS = 0, SPARE = 4, MANY = 0xc, NAMES = 0x14, NAMES_MANY = 0x24, SHEETS = 0x2c, SHEETS_MANY = 0x38 };
    struct Model { uint8_t unknown[0x54]; uint8_t *picture; Node **waiting; uint8_t unknown5c[0x14]; };
    struct Sheet { uint32_t unknown[2]; void *its; uint8_t unknownc[0x18]; };
    static_assert(sizeof(Model) == 0x70 && sizeof(Sheet) == 0x24);
    const auto room_freed = [self](uint32_t where) { freed(in<void *>(self, where)); };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const auto its = [self, i]() -> Model & { return in<Model *>(self, MODELS)[i]; };
        if (its().waiting) {
            list_emptied(its().waiting, [](uint8_t *entry) {
                deleted(in<void *>(entry, 4));
                destroyed(entry);
            });
            destroyed(its().waiting);
        }
        if (uint8_t *const picture = its().picture) ask(picture + 0x30, 0, 1u);
    }
    for (int32_t i = 0; i < in<int32_t>(self, NAMES_MANY); i++) destroyed(in<void **>(self, NAMES)[i]);
    room_freed(0x10);
    for (int32_t i = 0; i < in<int32_t>(self, SHEETS_MANY); i++)
        if (void *const its = in<Sheet *>(self, SHEETS)[i].its) {
            of(0xcc61a0, its);
            destroyed(its);
        }
    room_freed(0x40);
    each_ended(in<void *>(self, SHEETS), sizeof(Sheet), 4, 0x40b4c0);
    if (in(self, 0x30)) room_freed(0x30);
    static const uint8_t ROOMS[] = {0x14, 0x18, 0x1c, 0x20};
    for (const uint8_t room : ROOMS) room_freed(room);
    each_ended(in<void *>(self, MODELS), sizeof(Model), 0x10, 0x40b470);
    if (in(self, SPARE)) room_freed(SPARE);
}

// ---- 0x4d1190 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall amount_shown(uint8_t *self) {   // of whom the panel is about: a guest, one of the staff or an animal
    g_repeats_zzzzzq++;
    enum : uint32_t { WHO = 0x15c, WHICH = 0x154, GUEST = 0x12f4c64, STAFF = 0x13cdf10, FED = 0x130, IN_PARTS = 5 };
    uint8_t *const guest = part_of(self + WHO, GUEST), *const staff = part_of(self + WHO, STAFF), *const animal = part_of(self + WHO, ANIMAL);
    const uint32_t which = in(self, WHICH);
    if (guest) switch (which) {
        case 0: return of(0x4d0fa0, guest);
        case 1: return ask(guest, 0xe4);
        case 2: return ask(guest, 0xe8);
        case 3: return in(guest, 0x78);
        case 4: return of(0x4bfa20, guest);
        case 5: return in(guest, 0x74);
        case 6: return in(guest, 0x80);
        case 7: return in(guest, 0x84);
        case 8: return of(0x4bf100, guest);
        case 9: return of(0x4d0fa0, guest) << IN_PARTS;
        case 0xa: return ask(guest, 0xe4) << IN_PARTS;
        case 0xb: return ask(guest, 0xe8) << IN_PARTS;
        case 0xc: return of(0x4bfa20, guest) << IN_PARTS;
        case 0xd: return ask(guest, 0xec);
        default: return 0;
        }
    if (staff) {
        static const struct { uint32_t says, parts; } ALL[] = {{0x4d0fe0, 0}, {0xa898f0, 0}, {0xa899f0, 0}, {0xa89af0, 0}, {0xa894c0, 0}, {0xa895b0, 0}, {0xa896b0, 0}, {0xa897d0, 0}, {0xa886f0, 0}, {0x4d0fe0, IN_PARTS}, {0xa898f0, IN_PARTS}, {0xa899f0, IN_PARTS}, {0xa894c0, IN_PARTS}};
        return which < sizeof ALL / sizeof *ALL ? of(ALL[which].says, staff) << ALL[which].parts : 0;
    }
    if (!animal) return 0;
    if (which == 0xe) return whole((Exact)in<float>(animal, FED) * 100.0f);
    return which == 0xf ? of(0x4d10e0, animal) : 0;
}

// ---- 0x837df0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall rows_made(uint8_t *self, int32_t many) {   // more or fewer, what is in them kept
    g_repeats_zzzzzq++;
    struct Place { uint32_t unknown[3]; void *its; uint32_t size; };
    struct Rows { uint8_t unknown[0x10]; int32_t across, many; Place *all; } &rows = *(Rows *)self;
    Place *const old = rows.all;
    if (many > 0 && rows.across > 0) {
        rows.all = (Place *)room_for_many(rows.across * many * sizeof(Place));
        const int32_t kept = lesser(many, rows.many);
        for (int32_t row = 0; row < many; row++)
            for (int32_t i = 0; i < rows.across; i++) {
                const int32_t which = row * rows.across + i;
                rows.all[which] = row < kept ? old[which] : Place{{}, nullptr, 1};
            }
        for (int32_t row = kept; row < rows.many; row++)
            for (int32_t i = 0; i < rows.across; i++)
                if (void *const its = old[row * rows.across + i].its) freed(its);
    } else rows.all = nullptr;   // (the original stops here if there were any)
    rows.many = many;
    if (old) freed(old);
}

// ---- 0xbeafc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Page {   // corners' room on the card, found in lists by its link
    uint32_t table;
    void *its;
    uint32_t size;
    uint16_t used, unknowne;
    Node link;
    uint32_t more[4];
};
static_assert(offsetof(Page, link) == 0x10 && offsetof(Page, more) == 0x1c);
void *__thiscall corners_room(uint8_t *self, int32_t many, int32_t each) {
    g_repeats_zzzzzq++;
    enum : uint32_t { ONLY_WHOLE = 0x13d3172, CARD = 4, HOW = 0x3c4, ITS_DEVICE = 0x24c, MADE = 0x68, PUT_IN = 8, IN_USE = 0x1a4, USED = 0x1b4, FREE = 0x24, TAKEN = 0x34, OF_A_SIZE = 0x18, SIZES = 0x10 };
    const auto new_buffer = [self](uint32_t size, void **to) {
        void *const card = in<void *>(self, CARD);
        const uint32_t how = (in(card, HOW) >> 1 & 0x10) | 0x208;
        return com(in<void *>(card, ITS_DEVICE), MADE, size, how, 0u, 0u, to, 0u) == 0;
    };
    const auto new_page = [](uint32_t room, uint32_t table, void *its, uint32_t size) {
        Page *const page = (Page *)memory(room);
        page->its = its, page->size = size;
        page->used = page->unknowne = 0;
        page->table = table;
        page->link.value = page;
        return page;
    };
    void *buffer;
    const int32_t wanted = many * each;
    if (!at<uint8_t>(ONLY_WHOLE)) {
        const auto put_in = [&](Node *node, uint32_t is_quick) { return ask<void *>(node->value, PUT_IN, many, each, is_quick); };
        for (Node *node = in<Node *>(self, IN_USE); node && node->next; node = node->next)
            if (void *const its = put_in(node, 1)) return its;
        for (Node *node = in<Node *>(self, IN_USE); node && node->next; node = node->next)
            if (void *const its = put_in(node, 0)) {   // (it is full)
                unlink(node);
                put_first(node, in<Node *>(self, USED));
                return its;
            }
        int32_t size = 0x100000;
        while (size < wanted) size *= 2;
        if (!new_buffer(size, &buffer)) return nullptr;
        Page *const page = new_page(0x30, 0xfa5754, buffer, size);
        page->more[0] = page->more[1] = page->more[2] = 0;
        page->more[3] = (uint32_t)(uintptr_t)(self + 8);
        in((void *)page, 0x2c) = 0x2000;
        put_first(&page->link, in<Node *>(self, USED));
        return ask<void *>(page, PUT_IN, many, each, 0u);
    }
    int32_t size = 0x10, which = 0;   // a page for each, of four times the size before
    for (; size < wanted; size *= 4) which++;
    if (which > (int32_t)SIZES) return nullptr;
    uint8_t *const all = self + which * OF_A_SIZE;
    const auto used = [](Page *page) {
        in<uint8_t>((void *)page, 0x24) = 1;
        return &page->more[0];
    };
    for (Node *node = in<Node *>(all, FREE); node && node->next; node = node->next)
        if (!in<uint8_t>(node->value, 0x24)) {
            Page *const page = (Page *)node->value;
            unlink(node);
            put_first(node, in<Node *>(all, TAKEN));
            return used(page);
        }
    if (!new_buffer(size, &buffer)) return nullptr;
    Page *const page = new_page(0x28, 0xfa576c, buffer, size);
    page->more[0] = 0, page->more[1] = (uint32_t)(uintptr_t)page;
    put_first(&page->link, in<Node *>(all, TAKEN));
    return used(page);
}

// ---- 0x855dd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
template <class T> struct InOrder {
    T **all;
    int32_t many, room;
    void put(int32_t where, T *its) {
        if (many >= room) {
            const int32_t more = many > 0 ? many * 2 : 0x20;
            T **const old = all;
            all = (T **)room_for_many(more * 4);
            for (int32_t i = 0; i < where; i++) all[i] = old[i];
            all[where] = its;
            for (int32_t i = where; i < many; i++) all[i + 1] = old[i];
            room = more;
            freed(old);
        } else {
            for (int32_t i = many; i > where; i--) all[i] = all[i - 1];
            all[where] = its;
        }
        many++;
    }
};
struct Marked {   // lines on the ground, one for all that want the same
    uint32_t wanted, which, key, how[7];
    void *lines[4];
    uint32_t more[14];
};
static_assert(sizeof(Marked) == 0x70 && offsetof(Marked, more) == 0x38);
struct MarkedAt { uint32_t key; InOrder<Marked> all; uint32_t unknown[3]; uint8_t is_changed, unknown1d[3]; };
static_assert(sizeof(MarkedAt) == 0x20);
Marked *__thiscall marked(InOrder<MarkedAt> *self, uint32_t which, uint32_t key, const uint32_t *how) {
    g_repeats_zzzzzq++;
    enum : uint32_t { KIND = 2, LINES = 6 };
    InOrder<MarkedAt> &all = self[which];
    int32_t where;
    MarkedAt *group;
    if (tell<uint8_t>(0x84f1a0, &all, key, &where)) group = all.all[where];
    else {
        group = (MarkedAt *)memory(sizeof(MarkedAt));
        if (group) memset(group, 0, offsetof(MarkedAt, unknown1d));
        group->key = key;
        all.put(where, group);
    }
    if (tell<uint8_t>(0x84f280, group, how, &where)) {
        Marked *const its = group->all.all[where];
        its->wanted++;
        return its;
    }
    Marked *const its = (Marked *)memory(sizeof(Marked));
    if (its) {
        static const uint32_t EMPTY[14] = {0x130bc30, 4, 0, ~0u, 0, 0, 0, 0x130bc20, 4, 0, ~0u};   // (two texts)
        memset(its->lines, 0, sizeof its->lines);
        memcpy(its->more, EMPTY, sizeof EMPTY);
    }
    its->which = which, its->key = key;
    its->wanted = 1;
    memcpy(its->how, how, sizeof its->how);
    if (its->how[KIND] == 1) {
        const int32_t lines = tell<int32_t>(0xce7a50, called<void *>(0xce7cc0), its->how[0], (uint32_t)(uint8_t)its->how[LINES]);
        if (lines > 0) tell(0x855b90, its, lines);
    }
    group->all.put(where, its);
    return its;
}

// ---- 0xcb6c90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall skins_made(uint8_t *self, uint32_t, void *rooms) {   // each group's shape, the corners turned to how the card has them, and its triangles in strips
    g_repeats_zzzzzq++;
    struct Skin {
        const uint32_t *many;
        uint8_t *corners;
        void **strips;
        uint32_t strips_many;
        void **shapes;
        uint32_t unknown14;
        void *buffer, *triangles;
        uint32_t unknown20[2], bones;
        uint32_t unknown2c;
        const uint8_t *bone_of;
        uint32_t corners_many;
        int32_t is_on_card;
        uint8_t has_shadow;
        uint32_t like, groups;
    } &its = *(Skin *)self;
    static_assert(offsetof(Skin, bone_of) == 0x30 && offsetof(Skin, like) == 0x40);
    enum : uint32_t { ALLOCATED = 4, FOR_CORNERS = 0x10, FOR_STRIPS = 4, PACKED = 0x30, TRIANGLES_OF = 0x14, CORNERS_SET = 0x18, FILLED = 8, FILLED_DONE = 0xc, CARD_KIND = 0x13d3184 };
    const auto size_of = [](uint32_t like) { return ((uint32_t(__fastcall *)(uint32_t))0xbd4060)(like); };
    const auto corners_ended = [&its]() { of(0xc30fc0, its.corners); };
    const auto triangles_of = [](void *shape) { return ask<void *>(shape, TRIANGLES_OF); };
    uint32_t before = 0;
    for (uint32_t i = 0; i < its.groups; i++) {
        its.shapes[i] = (void *)(uintptr_t)shape_of(4, its.buffer, its.triangles, its.many[i], 0, its.corners_many, 0, before);
        before += its.many[i];
    }
    counted_less(its.triangles);
    if (at(CARD_KIND) == 1 && its.like & PACKED) {   // (that card has them plain)
        const uint32_t plain = its.like & ~PACKED, size = size_of(its.like);
        uint8_t *const more = ask<uint8_t *>(in<void *>(called<void *>(0xc374c0), 0x9c), ALLOCATED, FOR_CORNERS, size * its.corners_many);
        ((void(__fastcall *)(void *, uint32_t, void *, uint32_t, uint32_t))0xc31c70)(more, plain, its.corners, its.like, its.corners_many);
        corners_ended();
        its.corners = more;
        its.like = plain;
    }
    if (its.is_on_card >= 0) {
        const uint32_t size = size_of(its.like);
        its.buffer = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(its.corners_many, its.like, 0x204);
        void *const to = ask<void *>(its.buffer, FILLED, 0u, its.corners_many, 0u);
        memcpy(to, its.corners, its.corners_many * size);
        ask(its.buffer, FILLED_DONE);
        corners_ended();
        its.corners = nullptr;
    }
    ask(triangles_of(its.shapes[0]), FILLED_DONE);
    for (uint32_t i = 0; i < its.groups; i++) ask(its.shapes[i], CORNERS_SET, 0u, its.buffer);
    if (!its.corners) return;
    struct { uint32_t apart, unknown[3]; uint8_t *bones; uint32_t more[0x1c]; } where;   // of each thing a corner has
    tell(0xc31770, &where, its.corners, its.like);
    for (uint32_t i = 0; i < its.corners_many; i++)
        for (uint32_t k = 0; k < its.bones; k++) {
            uint8_t &bone = where.bones[i * where.apart + k];
            bone = its.bone_of[bone];
        }
    const uint32_t strips = its.groups + (its.has_shadow ? 1 : 0);
    if (its.strips) {
        freed(its.strips);
        its.strips = nullptr;
    }
    if (strips) its.strips = (void **)room_for_many(strips * 4);
    its.strips_many = strips;
    void *const triangles = triangles_of(its.shapes[0]);
    const uint16_t *from = ask<const uint16_t *>(triangles, FILLED, 0u, in(triangles, 8), 1u);
    void **to = its.strips;
    const auto strip = [&](uint32_t group, uint32_t how) {   // (first how much room it needs)
        const auto made = [&](void *room) {
            return ((uint32_t(__fastcall *)(void *, uint32_t, const uint16_t *, uint32_t, uint32_t, uint32_t, void *))0xbf3ba0)(its.corners, its.corners_many, from, its.many[group], its.like, how, room);
        };
        *to = ask<void *>(rooms, ALLOCATED, FOR_STRIPS, made(nullptr));
        made(*to++);
    };
    for (uint32_t i = 0; i < its.groups; i++) {
        if (its.has_shadow && i == 1) strip(i, i);
        strip(i, i == 0);
        from += its.many[i];
    }
    ask(triangles, FILLED_DONE);
}

// ---- 0xa1eba0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall kept_rooms_ended(uint8_t *self) {   // rooms that many have: the last to go frees them
    g_repeats_zzzzzq++;
    struct Shared { int32_t many; uint32_t unknown[2]; void *room; };
    enum : uint32_t { FIRST = 0xc, SECOND = 0x24 };
    const auto let_go = [](Shared *&its) {
        its->many--;
        Shared *const shared = its;
        if (shared->many) return;
        freed(shared->room);
        destroyed(shared);
    };
    list_emptied(&in<Node *>(self, FIRST), [&](uint8_t *its) {
        if (!its) return;
        unlink((Node *)(its + 8));
        let_go(in<Shared *>(its, 0));
        destroyed(its);
    });
    list_emptied(&in<Node *>(self, SECOND), [&](uint8_t *its) {
        if (!its) return;
        let_go(in<Shared *>(its, 4));
        destroyed(its);
    });
    static const uint8_t LAST[] = {8, 4, 0};
    for (const uint8_t one : LAST) let_go(in<Shared *>(self, one));
}

// ---- 0x8de6d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall borders_put(uint8_t *self, int32_t x, int32_t z) {   // at a square of an area, those on the sides that are its edge
    g_repeats_zzzzzq++;
    enum Way : uint8_t { A, B, C, D, E, F, G, H, NONE };   // all round, one after the other
    static const uint32_t PUT[] = {0x8dd8b0, 0x8dd9f0, 0x8ddaf0, 0x8de100, 0x8ddc50, 0x8ddda0, 0x8ddea0, 0x8de000};
    struct Edges { uint8_t unknown[0x40]; int32_t left, right, top, bottom; };
    const Edges &edges = *(const Edges *)self;
    const auto put = [&](const char *ways) {
        for (; *ways; ways++) tell(PUT[*ways - 'A'], self, x, z);
    };
    const bool is_left = x == edges.left, is_right = x == edges.right, is_top = z == edges.top, is_bottom = z == edges.bottom;
    if (edges.left == edges.right) {
        put(edges.top == edges.bottom ? "ABCDEFGH" : is_bottom ? "ABCDE" : is_top ? "EFGHA" : "AE");
    } else if (edges.top == edges.bottom) put(is_left ? "CBAHG" : is_right ? "CDEFG" : "CG");
    else if (is_left) put(is_bottom ? "ABC" : is_top ? "AHG" : "A");
    else if (is_right) put(is_bottom ? "CDE" : is_top ? "EFG" : "E");
    else if (is_bottom) put("C");
    else if (is_top) put("G");
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x45b690[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x8b, 0x11, 0x53, 0x55, 0x8b, 0x69, 0x28};
REWRITE("RepeatsZZZZZQ::NumbersWritten", 0x45b690, first_0x45b690, (&numbers_written), &g_repeats_zzzzzq);
static const uint8_t first_0x808910[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x18, 0x8b, 0x5d, 0x1c, 0x89};
REWRITE("RepeatsZZZZZQ::SectionWritten", 0x808910, first_0x808910, (&section_written), &g_repeats_zzzzzq);
static const uint8_t first_0x470b20[] = {0x83, 0xec, 0x2c, 0x8b, 0x41, 0x04, 0x8b, 0x48, 0x28, 0x8b, 0x54, 0x24, 0x30, 0x8b};
REWRITE("RepeatsZZZZZQ::NumberedRead", 0x470b20, first_0x470b20, (&numbered_read), &g_repeats_zzzzzq);
static const uint8_t first_0x806610[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x43, 0x04, 0x8b, 0x4b, 0x08, 0x3b};
REWRITE("RepeatsZZZZZQ::NoteRead", 0x806610, first_0x806610, (&note_read), &g_repeats_zzzzzq);
static const uint8_t first_0x8f7500[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x8b, 0x4e, 0x08, 0x57};
REWRITE("RepeatsZZZZZQ::LevelsMade", 0x8f7500, first_0x8f7500, (&levels_made), &g_repeats_zzzzzq);
static const uint8_t first_0x9e13b0[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x48, 0x85, 0xc0, 0x0f, 0x8e, 0x34};
REWRITE("RepeatsZZZZZQ::QuadsDrawn", 0x9e13b0, first_0x9e13b0, (&quads_drawn), &g_repeats_zzzzzq);
static const uint8_t first_0x785f70[] = {0x6a, 0xff, 0x68, 0x2a, 0x23, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZQ::ShownPartsEnded", 0x785f70, first_0x785f70, (&shown_parts_ended), &g_repeats_zzzzzq);
static const uint8_t first_0xaa03d0[] = {0x51, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x8b, 0x83, 0x3c, 0x01, 0x00, 0x00, 0x55, 0x56};
REWRITE("RepeatsZZZZZQ::PathJoined", 0xaa03d0, first_0xaa03d0, (&path_joined), &g_repeats_zzzzzq);
static const uint8_t first_0x4f5060[] = {0x53, 0x55, 0x56, 0xbb, 0x01, 0x00, 0x00, 0x00, 0x57, 0x8b, 0xf1, 0x8b, 0xeb, 0x8d};
REWRITE("RepeatsZZZZZQ::PanelSet", 0x4f5060, first_0x4f5060, (&panel_set), &g_repeats_zzzzzq);
static const uint8_t first_0xbe7b00[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x56, 0x10, 0x57, 0x33};
REWRITE("RepeatsZZZZZQ::BranchLost", 0xbe7b00, first_0xbe7b00, (&branch_lost), &g_repeats_zzzzzq);
static const uint8_t first_0x7b8e10[] = {0x6a, 0xff, 0x68, 0x99, 0x70, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZQ::WeatherEnded", 0x7b8e10, first_0x7b8e10, (&weather_ended), &g_repeats_zzzzzq);
static const uint8_t first_0x8ff1c0[] = {0x8a, 0x44, 0x24, 0x0c, 0x84, 0xc0, 0x53, 0x8b, 0x5c, 0x24, 0x0c, 0x55, 0x8b, 0x6c};
REWRITE("RepeatsZZZZZQ::WallPut", 0x8ff1c0, first_0x8ff1c0, (&wall_put), &g_repeats_zzzzzq);
static const uint8_t first_0x7223a0[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x4c, 0x24, 0x14, 0x85, 0xc9, 0x75, 0x09};
REWRITE("RepeatsZZZZZQ::GoesWith", 0x7223a0, first_0x7223a0, (&goes_with), &g_repeats_zzzzzq);
static const uint8_t first_0xac2100[] = {0x6a, 0xff, 0x68, 0x6b, 0x87, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZQ::EdgesChanged", 0xac2100, first_0xac2100, (&edges_changed), &g_repeats_zzzzzq);
static const uint8_t first_0x40c980[] = {0x6a, 0xff, 0x68, 0x2e, 0x53, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZQ::ModelsEnded", 0x40c980, first_0x40c980, (&models_ended), &g_repeats_zzzzzq);
static const uint8_t first_0x4d1190[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x5c, 0x01, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZQ::AmountShown", 0x4d1190, first_0x4d1190, (&amount_shown), &g_repeats_zzzzzq);
static const uint8_t first_0x837df0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x18, 0x8b, 0x46};
REWRITE("RepeatsZZZZZQ::RowsMade", 0x837df0, first_0x837df0, (&rows_made), &g_repeats_zzzzzq);
static const uint8_t first_0xbeafc0[] = {0x51, 0xa0, 0x72, 0x31, 0x3d, 0x01, 0x53, 0x55, 0x56, 0x57, 0x33, 0xdb, 0x3a, 0xc3};
REWRITE("RepeatsZZZZZQ::CornersRoom", 0xbeafc0, first_0xbeafc0, (&corners_room), &g_repeats_zzzzzq);
static const uint8_t first_0x855dd0[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xec, 0x0c, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x55, 0x56};
REWRITE("RepeatsZZZZZQ::Marked", 0x855dd0, first_0x855dd0, (&marked), &g_repeats_zzzzzq);
static const uint8_t first_0xcb6c90[] = {0x81, 0xec, 0x8c, 0x00, 0x00, 0x00, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x44, 0x33};
REWRITE("RepeatsZZZZZQ::SkinsMade", 0xcb6c90, first_0xcb6c90, (&skins_made), &g_repeats_zzzzzq);
static const uint8_t first_0xa1eba0[] = {0x6a, 0xff, 0x68, 0xde, 0xa9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZQ::KeptRoomsEnded", 0xa1eba0, first_0xa1eba0, (&kept_rooms_ended), &g_repeats_zzzzzq);
static const uint8_t first_0x8de6d0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x40, 0x8b, 0x56, 0x44, 0x3b, 0xc2, 0x57, 0x0f};
REWRITE("RepeatsZZZZZQ::BordersPut", 0x8de6d0, first_0x8de6d0, (&borders_put), &g_repeats_zzzzzq);
