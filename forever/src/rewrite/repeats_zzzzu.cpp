// More of the same kind: a land's heights put back, lists of what is in a park, a renderer ended, sets of things given to a larger grid, paths of files
// said from the folder one is in, lights that shine by night.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzu;

enum : uint32_t { MAKER_PART = 0x130ac18, CARD = 0x13d0db8, TITLES = 0x1303cfc, STYLES = 0x12f8084, STYLE_ROOT = 0x28 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
uint8_t *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
void ended_with(void *thing, uint32_t ender) {
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
void each_ended(uint32_t *all, uint32_t size, uint32_t ender) {   // (how many there are stands before them)
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, all[-1], ender);
    freed(all - 1);
}
void put_first(Node *list, Node *node) {
    node->next = list->next;
    list->next->prev = node;
    node->prev = list;
    list->next = node;
}
void *styles() {   // (the root of what windows look like)
    if (!at(STYLES)) made_in(0x54, 0x659770, 0u);
    return in<void *>(at<void *>(STYLES), STYLE_ROOT);
}
Block looked_up_plainly(const char *name) {   // one of the game's texts, not looked at first
    const GameTextRef found(name);
    return words_of(found);
}
struct Whose { uint32_t kind_of, part_at; };
template <uint32_t N> void kinds_told(uint8_t *maker, uint32_t global, const Whose (&parts)[N]) {   // what a class is, told to its maker (its own, when none is given) the first time
    enum : uint32_t { IS_TOLD = 4 };
    uint8_t *const known = maker ? maker : at<uint8_t *>(global);
    if (!known[IS_TOLD])
        for (const Whose &one : parts) {
            uint32_t kind[5];
            tell(0xbecc10, known, tell(0xbeca40, kind, one.kind_of, one.part_at));
            tell(0xbec5e0, kind);
        }
    if (!maker) at<uint8_t *>(global)[IS_TOLD] = 1;
}

// ---- 0x91e410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall heights_put_back(uint8_t *self) {   // those that a waterfall changed, and the water looked for anew
    g_repeats_zzzzu++;
    enum : uint32_t { FLAGS = 0x40, IS_CHANGED = 1, IS_KEPT = 0x20, FALL = 0xf0, SQUARES = 0x110, MANY = 0x118, LAND = 0x54, HEIGHTS = 0x24, CHANGED = 0xc, ALL_OF_IT = 0x23 };
    struct Square { uint32_t unknown0; int32_t x, z; uint32_t corners[4]; };
    static_assert(sizeof(Square) == 0x1c);
    if (!(self[FLAGS] & IS_CHANGED)) return;
    void *const map = called<void *>(0x40a090);
    made_known(map);
    uint8_t *const land = in<uint8_t *>(map, LAND);
    int32_t from_x = land[4], from_z = land[5], to_x = 0, to_z = 0;
    const int32_t many = in<int32_t>(self, MANY);
    const Square *const squares = in<const Square *>(self, SQUARES);
    for (int32_t i = 0; i < many; i++) {
        const Square &its = squares[i];
        if (its.x < from_x) from_x = its.x;
        if (its.x > to_x) to_x = its.x;
        if (its.z < from_z) from_z = its.z;
        if (its.z > to_z) to_z = its.z;
    }
    for (int32_t i = 0; i < many; i++) {
        uint32_t *const to = in<uint32_t *>(land, HEIGHTS) + ((uint8_t)squares[i].z * land[4] + (uint8_t)squares[i].x) * 6;
        for (uint32_t c = 0; c < 4; c++) to[c] = squares[i].corners[c];
    }
    tell(0x919b20, self, &from_x, &from_z, &to_x, &to_z);
    ask(land, CHANGED, from_x, from_z, to_x, to_z, (uint32_t)ALL_OF_IT);
    ((void(__fastcall *)(uint32_t, uint32_t, int32_t, int32_t))0x8fb270)((uint8_t)from_x, (uint8_t)from_z, to_x, to_z);
    uint32_t found;
    if (tell(0x925bc0, called<void *>(0x624440), self + FALL, &found) && !(self[FLAGS] & IS_KEPT)) tell(0x927630, called<void *>(0x624440), self + FALL, 1u);
    in(self, FLAGS) &= ~(uint32_t)IS_CHANGED;
}

// ---- 0xa38ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall rows_made_again(uint8_t *self) {   // one for each thing, under a heading for those of a kind
    g_repeats_zzzzu++;
    enum : uint32_t { OF = 0x11c, THINGS = 0x208, THING = 0x134288c, DESIGN = 0x9c, WIDE = 0x128, ROWS = 0x15c, SHOWS = 0xe4, SPACE = 0x13049e4, HEADING_LOOK = 0x13428a0, ROW_LOOK = 0x13428a4, HEADING_COLOUR = 0x10f2080, ODD_COLOUR = 0x10f2070, EVEN_COLOUR = 0x10f2078 };
    struct Shown { uint32_t is_heading; void *row, *heading; };
    of(0xa36b40, self);
    int32_t many = 0;
    uint8_t *heading = nullptr;
    const auto put = [&](uint8_t *row, bool is_heading) {   // the last above those before it
        tell(0x6b1330, row, is_heading ? 6u : 7u, in(self, WIDE));
        Node *const node = (Node *)memory(sizeof(Node));
        if (node) {
            Shown *const its = (Shown *)memory(sizeof(Shown));
            if (its) *its = {is_heading, is_heading ? nullptr : row, is_heading ? row : nullptr};
            node->value = its;
        }
        put_first(in<Node *>(self, ROWS), node);
        many++;
    };
    for (Node *node = in<Node *>(in<void *>(self, OF), THINGS); node->next; node = node->next) {
        uint8_t *const thing = other<THING>(node->value, 0);
        if (!heading || !tell<uint8_t>(0xa364a0, heading, in(thing, DESIGN))) {
            heading = (uint8_t *)memory(0x10c);
            if (heading) {
                const uint32_t whose = in(self, OF);
                {
                    Text title;
                    tell(0x41c740, &title, at(HEADING_LOOK));
                    tell(0x6af7e0, heading, at(HEADING_LOOK), &title);
                }
                in(heading, 0) = 0xf89a60;
                in(heading, 4) = 0xf89a48;
                in(heading, 0xd4) = whose;
                in(heading, 0x108) = 0;
                at<uint8_t *>(HEADING_LOOK)[4] = 1;
                for (uint32_t i = 0; i < 6; i++) in(heading, 0xd8 + i * 4) = in(heading, 0xf0 + i * 4) = 0;
            }
            tell(0xa364a0, heading, in(thing, DESIGN));
            tell(0x6b0230, heading, (uint32_t)SPACE, 0u);
            tell(0x6ad0b0, heading, at(HEADING_COLOUR));
            put(heading, true);
        }
        uint8_t *row = (uint8_t *)memory(0x128);
        if (row) {
            Text title;
            tell(0x6a39d0, &title, in<uint8_t *>(in<void *>(thing, DESIGN), 0x6c) + 0xb4, self, at(ROW_LOOK));
            row = tell<uint8_t *>(0xa37a50, row, 0u, &title, self, thing, heading);
        }
        tell(0x6b0230, row, (uint32_t)SPACE, 0u);
        tell(0x6ad0b0, row, at(many & 1 ? ODD_COLOUR : EVEN_COLOUR));
        put(row, false);
    }
    ask(self, SHOWS);
}

// ---- 0x9bc930 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall particles_counted(uint8_t *self, uint32_t) {   // and said, when there is an effect to count them of
    g_repeats_zzzzu++;
    enum : uint32_t { LINE = 0x48, SAID = 0x114, SHOWN = 0x58, IS_SHOWN = 0xc, ITS = 0x68, EFFECT = 0xcc };
    Text said(wide_text(""));
    if (in(in<void *>(self, SHOWN), IS_SHOWN))
        if (void *const effect = in<void *>(in<void *>(self, ITS), EFFECT)) {
            char number[16];
            ((char *(__cdecl *)(uint32_t, char *, int))0xde07de)(of(0x9c6a20, effect), number, 10);
            add_letters(said.block, number);
            const Text what(wide_text(" Particles"));
            added(said.block, what.block);
        }
    text_shared(in<Block>(in<void *>(self, LINE), SAID), said.block);
}

// ---- 0xc07750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall renderer_ended(uint8_t *self) {
    g_repeats_zzzzu++;
    enum : uint32_t { SECOND = 0x210, SHOWN_MANY = 0x224, SHOWN = 0x230, DEVICE = 0x24c, STAGES = 0x514, STAGE_SIZE = 0x54, STAGES_MANY = 4 };
    struct Counted { void *table; uint16_t holders; };
    struct Shared { void *table; uint32_t holders; };
    static const uint32_t TABLES[][2] = {{0, 0xfa6138}, {SECOND, 0xfa6264}};
    tables_set(self, TABLES);
    const auto released = [](void *thing) { ((uint32_t(__stdcall *)(void *))in(in<void *>(thing, 0), 8))(thing); };
    ended_with(in<void *>(self, 0x478), 0xc091b0);
    ended_with(in<void *>(self, 0x474), 0xc9c110);
    static const uint16_t COUNTED[] = {0x1f4, 0x1f8}, SHARED[] = {0x454, 0x458}, OWN[] = {0x45c, 0x460};
    for (const uint32_t where : COUNTED) {
        Counted *&its = in<Counted *>(self, where);
        if (!its) continue;
        if (!--its->holders) deleted(its);
        its = nullptr;
    }
    for (const uint32_t where : SHARED) {
        Shared *&its = in<Shared *>(self, where);
        if (!its) continue;
        if (its->holders == 1) deleted(its);
        else its->holders--;
        its = nullptr;
    }
    for (const uint32_t where : OWN) {
        deleted(in<void *>(self, where));
        in(self, where) = 0;
    }
    static const struct { uint32_t where, ender; } PLAIN[] = {{0x464, 0xbfa860}, {0x468, 0xc2f1d0}, {0x470, 0xc5cd60}, {0x46c, 0xbfc750}};
    for (const auto &one : PLAIN) {
        ended_with(in<void *>(self, one.where), one.ender);
        in(self, one.where) = 0;
    }
    for (uint32_t i = 0; i < in(self, SHOWN_MANY); i++) released(in<void *>(in<void **>(self, SHOWN)[i], 0xc));
    released(in<void *>(self, DEVICE));
    at(CARD) = 0;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + STAGES, STAGE_SIZE, STAGES_MANY, 0xc07340);
    of(0xbea1c0, self + 0x4a4);
    of(0xbd1880, self + 0x47c);
    of(0xbd6fe0, self + SECOND);
    of(0xbd41d0, self);
}

// ---- 0x723e50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sets_made_again(uint8_t *self) {   // for a grid of another size: what each is of and its number kept, all else begun anew
    g_repeats_zzzzu++;
    enum : uint32_t { ACROSS = 0x5c, DOWN = 0x5d, BLOCKS_ACROSS = 0x60, BLOCKS_DOWN = 0x64, SETS = 0x68, SETS_MANY = 0x70, BLOCK = 16, REFERENCE_SIZE = 0x14 };
    struct Set { uint32_t of[5], *pieces, number, unknown1c; };
    static_assert(sizeof(Set) == 0x20);
    const auto set_at = [self](int32_t i) -> Set & { return in<Set *>(self, SETS)[i]; };
    const int32_t many = in<int32_t>(self, SETS_MANY);
    uint32_t *kept = (uint32_t *)room_for_many(many * REFERENCE_SIZE + 4);
    if (kept) {
        *kept++ = many;
        ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t, uint32_t))0xddcf99)(kept, REFERENCE_SIZE, many, 0x42e030, 0x40f730);
    }
    const auto reference_at = [kept](int32_t i) { return (uint8_t *)kept + i * REFERENCE_SIZE; };
    uint32_t *const numbers = (uint32_t *)room_for_many(many * 4);
    for (int32_t i = 0; i < many; i++) {
        refers_as(reference_at(i), (uint8_t *)&set_at(i));
        numbers[i] = set_at(i).number;
        if (uint32_t *const pieces = set_at(i).pieces) each_ended(pieces, 0x4c, 0x725a20);
    }
    in(self, SETS_MANY) = 0;
    in(self, BLOCKS_ACROSS) = (self[ACROSS] + BLOCK) / BLOCK;
    in(self, BLOCKS_DOWN) = (self[DOWN] + BLOCK) / BLOCK;
    for (int32_t i = 0; i < many; i++) {
        tell(0x723c20, self, reference_at(i));
        set_at(i).number = numbers[i];
    }
    if (kept) each_ended(kept, REFERENCE_SIZE, 0x40f730);
    freed(numbers);
}

// ---- 0xa052e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall saved_choice_made(uint8_t *self) {   // the window for a choice kept, its picture and its title
    g_repeats_zzzzu++;
    enum : uint32_t { WINDOW = 8, SHOWS = 0xc, PICTURE = 0x58, TAKES = 4, OVER = 4, LOOK = 0x9165 };
    tell(0x63d060, self, styles());
    in(self, 0) = 0xf87054;
    tell(0x63c840, self + WINDOW, 0u, styles());
    in(self, WINDOW + 0x4c) = 0;
    static const uint32_t TABLES[][2] = {{8, 0xf87098}, {0xc, 0xf87084}, {0x28, 0xf87058}};
    tables_set(self, TABLES);
    in<void *>(self, PICTURE) = made_in(0x164, 0x6a2620, 0u, 0u, self + SHOWS, (uint32_t)LOOK);
    {
        Found title;
        void *const its = tell<void *>(0x41cb90, &title, "SavedSelectionDialog_TitleIcon", (uint32_t)TITLES, 1u);
        void *const root = styles();
        tell(0x63b3d0, root, 0u, in(self, PICTURE), its);
    }
    ask(self + SHOWS, TAKES, in(self, PICTURE));
    of(0x6b0990, in<void *>(self, PICTURE));
    if (void *const over = in<void *>(self, OVER))
        if (void *const window = in<void *>(over, 0xf4))
            if (void *const its = in<void *>(window, 0xd8)) of(0x6b0990, its);
    return self;
}

// ---- 0x729640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall path_watched(uint8_t *self, uint8_t *maker, uint8_t *path) {   // by what is on it from now on: its square is free of choices
    g_repeats_zzzzu++;
    enum : uint32_t { ITS_CLASS = 0x13063ac, KIND = 0x13063a0, IS_KIND = 0x34, PATH = 0x38, CHOICES = 0x12f468c };
    struct { uint32_t how, none; } const begun = {8, 0};
    struct Choices { uint32_t unknown0[2]; int32_t across, down; uint16_t *all; };
    in(self, 0) = 0xf2694c;
    tell(0x48c9c0, self + 8, self, &begun);
    of(0x4749d0, self + 0x2c);
    in<uint16_t>(self, 0x32) = 0;
    in(self, 0x3c) = 0;
    static const uint32_t TABLES[][2] = {{0, 0xf6a5ec}, {8, 0xf6a5e0}, {0x2c, 0xf6a5c4}};
    tables_set(self, TABLES);
    in<uint8_t *>(self, PATH) = path;
    static const Whose PARTS[] = {{0x13063c4, 0}, {0x12f4640, 8}, {0x12f007c, 0x2c}};
    kinds_told(maker, ITS_CLASS, PARTS);
    self[IS_KIND] = part_or_none(path, KIND) != nullptr;
    of(0x7286f0, self);
    const uint8_t *const its = in<const uint8_t *>(self, PATH);
    if (!its) return self;
    const int32_t x = its[0x88], z = its[0x89];
    const Choices *choices = at<const Choices *>(CHOICES);
    if (!choices) choices = called<const Choices *>(0x494470);
    if (x < choices->across && z < choices->down) choices->all[choices->across * z + x] = 0;
    return self;
}

// ---- 0x45fad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall path_from_here(const Block &path, Block &to) {   // a file's, from the folder one is in, when it is a whole one
    g_repeats_zzzzu++;
    let_go(to);
    to = wide_text("");
    const auto next_in = [](const Block &text, const char *what, uint32_t from) { return tell<int32_t>(0xbd0960, (void *)&text, what, from); };
    const auto last_in = [](const Block &text, const char *what, uint32_t from) { return tell<int32_t>(0xbd0ab0, (void *)&text, what, from); };
    if (next_in(path, ":", 0) == -1) {
        text_shared(to, path);
        return;
    }
    Text here;
    {
        Text folder;
        joined(*of<Block *>(0x458130, &folder), &here.block, "\\");
    }
    uint32_t alike = 0;
    for (; alike < here.block->length; alike++) {
        const uint16_t its = alike < path->length ? path->wide[alike] : 0;
        if (its != own_letter(here.block, alike)) break;
    }
    const int32_t rest = last_in(path, "\\", alike) + 1;
    int32_t up = 0;
    for (int32_t slash = last_in(here.block, "\\", alike); slash != -1; slash = next_in(here.block, "\\", slash + 1)) up++;
    for (int32_t i = 1; i < up; i++) add_letters(to, "..\\");
    Text end;
    const Block *const its = part_of_text(path, &end.block, rest, -1);
    added(to, *its);
}

// ---- 0x8da980 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lit_things_shown(uint8_t *self, uint32_t) {   // by day or by night; one that is gone let go of each time
    g_repeats_zzzzu++;
    struct Handle { uint32_t unknown0[3]; void *object; };
    struct Lit { float place[3]; uint32_t unknownc[2]; Handle *handle; uint32_t unknown18[3]; uint8_t *look; };
    struct All { int32_t many; uint32_t unknown4; Lit **all; int32_t turn; uint32_t unknown10; uint8_t is_lit, is_hidden; };
    static_assert(offsetof(Lit, look) == 0x24 && offsetof(All, is_lit) == 0x14);
    enum : uint32_t { IS_NIGHT = 0x10edc28, ARE_HIDDEN = 0x10edcf0, DESIGN = 0x9c, NAME = 0x48, LOOKS = 0x50, LOOK = 0x54, FLAGS = 0x14, IS_HIDDEN = 1, IS_DRAWN = 2 };
    All &its = *(All *)self;
    if (its.many) {
        if (its.turn >= its.many) its.turn = 0;
        Lit *const one = its.all[its.turn];
        if (!one->handle->object) {
            its.many--;
            of(0x8da1b0, one);
            destroyed(one);
            its.all[its.turn] = its.all[its.many];
        } else its.turn++;
    }
    const auto shown_or_not = [&its](uint8_t *look) {
        if (its.is_hidden != (look[FLAGS] & IS_HIDDEN)) tell(0x861050, look, (uint32_t)its.is_hidden);
    };
    const bool is_night = at(IS_NIGHT) != 0;
    if (its.is_lit != is_night) {
        its.is_lit = is_night;
        void *const looks = called<void *>(0x841750);
        for (int32_t i = 0; i < its.many; i++) {
            Lit &one = *its.all[i];
            ended_with(one.look, 0x86a0d0);
            one.look = nullptr;
            uint8_t *const thing = (uint8_t *)find_interface((uint8_t *)one.handle, (const int32_t *)ATTRACTION);
            if (!thing) continue;
            alignas(16) const float place[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {one.place[0], one.place[1], one.place[2], 1}};
            int32_t which = its.is_lit;
            tell(0x840070, looks, in(thing, DESIGN), &which);
            uint8_t *look = (uint8_t *)memory(0x190);
            if (look) {
                void *const design = in<void *>(thing, DESIGN);
                const uint32_t *const all = in<const uint32_t *>(design, LOOK);
                look = tell<uint8_t *>(0x86d3a0, look, all[which < in<int32_t>(design, LOOKS) ? which : 0], in(design, NAME), 0u, 0u, 0u, 0u, 0u);
            }
            one.look = look;
            if (!(in(look, FLAGS) & IS_DRAWN)) {
                in(look, FLAGS) |= IS_DRAWN;
                of(0x8656e0, look);
            }
            tell(0x869400, one.look, place);
            shown_or_not(one.look);
        }
    }
    const bool are_hidden = at(ARE_HIDDEN) != 0;
    if (its.is_hidden == are_hidden) return;
    its.is_hidden = are_hidden;
    for (int32_t i = 0; i < its.many; i++)
        if (uint8_t *const look = its.all[i]->look) shown_or_not(look);
}

// ---- 0x677d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall groups_listed(uint8_t *self) {   // a row for each that has something of the kind asked for
    g_repeats_zzzzu++;
    enum : uint32_t { PARK = 0x1106e38, GROUPS = 0x84c, MANY = 8, KIND = 2, LOOK = 0x12f81ac, LIST = 0xf0, WIDE = 0x10c, SHOWS = 0xf4 };
    uint8_t *const groups = at<uint8_t *>(PARK) + GROUPS;
    for (int32_t i = 0; i < in<int32_t>(groups, MANY); i++) {
        if (tell<int32_t>(0x45ef10, groups, i, (uint32_t)KIND) < 0) continue;
        Text name;
        tell(0x672380, groups, &name, i);
        void *row = memory(0x134);
        if (row) {
            const Block whole = name.shared();
            Text its_name, title;
            joined("Group_Containing_", &its_name.block, name.block);
            tell(0x6a39d0, &title, &its_name, self, at(LOOK));
            row = tell<void *>(0x6755a0, row, 0u, &title, whole, 0u, self, i);
        }
        if (!row) continue;
        tell(0x6728b0, row, self + LIST);
        tell(0x6b1330, row, 6u, in(self, WIDE));
        ask(row, SHOWS);
    }
}

// ---- 0xabe3c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_edges_put(uint8_t *self, void *to) {   // where a tile of it has none beside it, on the sides that may have one
    g_repeats_zzzzu++;
    enum Side : uint32_t { WEST = 1, SOUTH = 2, EAST = 4, NORTH = 8 };
    enum : uint32_t { FROM_X = 0x4c, FROM_Z = 0x50, TO_X = 0x54, TO_Z = 0x58, TILES = 0x5c, TILE_SIZE = 0x58, WATER = 0x48, PLACE = 0x40, SPOT_OF = 0x1c };
    struct Spot { uint32_t unknown0[4], water, unknown14; };
    const int32_t across = in<int32_t>(self, TO_X) - in<int32_t>(self, FROM_X) + 1, down = in<int32_t>(self, TO_Z) - in<int32_t>(self, FROM_Z) + 1, many = across * down;
    uint8_t *const sides = (uint8_t *)room_for_many(many);
    for (int32_t i = 0; i < many; i++) sides[i] = 0;
    const auto tile_at = [self](int32_t i) { return other<POOL_TILE>(in<uint8_t *>(self, TILES) + i * TILE_SIZE, 0); };
    const auto may_have = [](void *tile, Side side) { return tell<uint8_t>(0xaade10, tile, (uint32_t)side) != 0; };
    const auto line_gone = [&](int32_t first, int32_t step, int32_t length, Side start, Side end) {
        void *before = nullptr;
        int32_t i = first;
        for (int32_t n = 0; n < length; n++, i += step) {
            void *const tile = tile_at(i);
            if (tile) {
                if (!before && may_have(tile, start)) sides[i] |= start;
            } else if (before && may_have(before, end)) sides[i - step] |= end;
            before = tile;
        }
        if (before && may_have(before, end)) sides[i - step] |= end;
    };
    for (int32_t z = 0; z < down; z++) line_gone(z * across, 1, across, WEST, EAST);
    for (int32_t x = 0; x < across; x++) line_gone(x, across, down, NORTH, SOUTH);
    for (int32_t i = 0; i < many; i++) {
        if (!sides[i]) continue;
        Spot spot;
        of(0x843900, &spot);
        ask(tile_at(i) + PLACE, SPOT_OF, &spot);
        spot.water = in(self, WATER);
        tell(0x80b670, to, made_in(0x44, 0x80b940, &spot, (uint32_t)sides[i], 0u, 0u, ~0u, 0u));
    }
    if (sides) freed(sides);
}

// ---- 0xca2f10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall files_sought(uint8_t *self, uint8_t *library, const Block &folder, const Block &kind) {   // those of a kind in a folder of an archive
    g_repeats_zzzzu++;
    enum : uint32_t { LIBRARY = 4, KIND = 8, FOUND = 0xc, FIRST = 0x10, ARCHIVE = 0x40, IS_FOLDER = 2 };
    struct Entry { const uint8_t *what; uint32_t first; };
    in(self, 0) = 0xfbf334;
    in<uint8_t *>(self, LIBRARY) = library;
    Block &its_kind = in<Block>(self, KIND);
    its_kind = kind;
    its_kind->holders++;
    bool is_any;
    {
        const Text any(made_by(0xbcfb10, "*.*"));
        is_any = !tell(0xbcf040, &its_kind, &any);
    }
    if (is_any) {
        let_go(its_kind);
        its_kind = made_by(0xbcfb10, "*");
    }
    Text path(folder);
    folder->holders++;
    const auto cut = [&path](uint32_t from, uint32_t many) {
        Text part;
        text_shared(path.block, *tell<const Block *>(0xbd0e90, &path, &part, from, many));
    };
    const auto letter = [&path](uint32_t i) -> char & { return own_byte((Text &&)path, i); };
    if (path.block->length && letter(0) == '\\') cut(1, ~0u);
    if (const uint32_t length = path.block->length)
        if (letter(length - 1) == '\\') cut(0, path.block->length - 1);
    for (uint32_t i = 0; i < path.block->length; i++)
        if (letter(i) == '\\') letter(i) = '/';
    if (path.block->room <= path.block->length || path.block->bytes[path.block->length]) {
        tell(0xbd02b0, &path, path.block->length);
        path.block->bytes[path.block->length] = 0;
    }
    const Entry *const found = tell<const Entry *>(0xcb7b80, in<void *>(library, ARCHIVE), path.block->bytes, 1u);
    in<const Entry *>(self, FOUND) = found;
    if (found && found->what[1] == IS_FOLDER) {
        in(self, FIRST) = found->first;
        of(0xca2ba0, self);
    } else in(self, FIRST) = 0;
    return self;
}

// ---- 0xb71e30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall release_asked(uint8_t *self, uint8_t *animal) {   // whether to let it go, when it may be
    g_repeats_zzzzu++;
    enum : uint32_t { MAY_GO = 0xfc, READY = 0x130, LEAST = 0xf29660, BOX = 0x6c, ANSWERED = 0x4c, WHICH = 0x94 };
    void *const box = in<void *>(self, BOX);
    if (animal[MAY_GO] && in<const float>(animal, READY) >= at<const float>(LEAST)) {
        const Text message(looked_up_plainly("ReleaseAnimalConfirmMessage"));
        of(0x6a65b0, box);
        const Block start = wide_text(""), title = wide_text("");
        box_asks(in<void *>(self, BOX), message.shared(), title, self + ANSWERED, YES_OR_NO, start);
        kept_anew(self + WHICH, 0xf29584, animal, 0x44e540);
        return;
    }
    of(0x6a65b0, box);
    box_says(in<void *>(self, BOX), "ReleaseAnimalFailMessageBoxMessage");
}

// ---- 0xc6a720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall titled_row_made(uint8_t *self, void *name, uint32_t flags) {   // a window's own: its title, then what closes it and what makes it larger
    g_repeats_zzzzu++;
    enum : uint32_t { ROWS = 0xb0, INDENT = 0xc8, SIZE = 0xd0, TITLE = 0xe0, IS_TITLE = 4, TITLE_LOOK = 0x400, WIDE = 0x1010 };
    enum Does : uint32_t { CLOSES = 0, MAXIMISES = 3 };
    struct Colour { uint32_t all; };
    struct Counted { uint32_t table; int32_t holders; void *its; uint32_t does; };
    struct List { Node *first; uint32_t none, unknown8; Node *last_next; void *last; uint32_t unknown14; };
    tell(0xc65f20, self, name, flags | IS_TITLE);
    List &rows = in<List>(self, ROWS);
    rows.unknown8 = rows.unknown14 = rows.none = 0;
    rows.first = (Node *)&rows.last_next;
    rows.last = &rows;
    rows.last_next = nullptr;
    in<float>(self, INDENT) = 0.04f;
    in<float>(self, SIZE) = 1;
    in(self, 0) = 0xfb86a0;
    void *const title = made_in(0xf0, 0xc661d0, name, Colour{0xfff0f0f0}, (uint32_t)TITLE_LOOK);
    in<void *>(self, TITLE) = title;
    tell(0xc69f00, self, title);
    static const struct { const char *mark, *name; Does does; } BUTTONS[] = {{" x ", "close", CLOSES}, {" - ", "maximise", MAXIMISES}};
    for (const auto &one : BUTTONS) {
        Counted *const heard = (Counted *)memory(sizeof(Counted));
        if (heard) *heard = {0xfb75e4, 0, self, one.does};
        heard->holders++;
        {
            Text mark, its_name;
            void *button = memory(0x100);
            if (button) {
                void *shown = memory(0xf0);
                if (shown) {
                    mark.block = wide_text(one.mark);
                    shown = tell<void *>(0xc661d0, shown, &mark, Colour{0xffffffff}, 0u);
                }
                its_name.block = wide_text(one.name);
                const uint32_t nowhere[2] = {0, 0};
                button = tell<void *>(0xc69cf0, button, &its_name, shown, &heard, (uint32_t)WIDE, nowhere, 1.0f, 0u, Colour{0xff202020}, 0u, 1u);
            }
            tell(0xc69f00, self, button);
        }
        if (!--heard->holders) deleted(heard);
    }
    return self;
}

// ---- 0xb9dee0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall edges_cost(uint8_t *self, int32_t from_x, int32_t from_z, int32_t to_x, int32_t to_z) {   // of taking away what may go from there: what then stands open is closed, what stood between is paid back
    g_repeats_zzzzu++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, THINGS = 0x74, THING_SIZE = 0xb8, THING = 0x13d05fc, DESIGN = 0x50, OPEN_COST = 0x34, SHARED_COST = 0x30, MAY_GO = 2, GOES = 0x80000000 };
    struct Square { int32_t which; uint32_t unknown4[4]; uint8_t unknown14, flags, unknown16[2]; };
    static_assert(sizeof(Square) == 0x18 && offsetof(Square, flags) == 0x15);
    const int32_t across = to_x - from_x, down = to_z - from_z, wide = across + 3, many = wide * (down + 3);
    int32_t *const all = many ? (int32_t *)room_for_many(many * 4) : nullptr;   // (one more on each side)
    const auto around = [&](int32_t x, int32_t z) -> int32_t & { return all[(z - from_z + 1) * wide + x - from_x + 1]; };
    const auto square = [self](int32_t x, int32_t z) -> const Square & { return in<const Square *>(self, SQUARES)[in<int32_t>(self, WIDE) * z + x]; };
    for (int32_t x = from_x; x <= to_x; x++) around(x, from_z - 1) = from_z - 1 >= 0 ? square(x, from_z - 1).which : -1;
    for (int32_t x = from_x; x <= to_x; x++) around(x, to_z + 1) = to_z + 1 < in<int32_t>(self, HIGH) ? square(x, to_z + 1).which : -1;
    for (int32_t z = from_z; z <= to_z; z++) around(from_x - 1, z) = from_x - 1 >= 0 ? square(from_x - 1, z).which : -1;
    for (int32_t z = from_z; z <= to_z; z++) around(to_x + 1, z) = to_x + 1 < in<int32_t>(self, WIDE) ? square(to_x + 1, z).which : -1;
    around(from_x - 1, from_z - 1) = around(from_x - 1, to_z + 1) = around(to_x + 1, from_z - 1) = around(to_x + 1, to_z + 1) = -1;
    for (int32_t x = from_x; x <= to_x; x++)
        for (int32_t z = from_z; z <= to_z; z++) {
            const Square &its = square(x, z);
            around(x, z) = its.which >= 0 && its.flags & MAY_GO ? (int32_t)(its.which | GOES) : its.which;
        }
    int32_t cost = 0;
    for (int32_t x = from_x; x <= to_x; x++)
        for (int32_t z = from_z; z <= to_z; z++) {
            const int32_t own = around(x, z);
            if (own == -1 || own >= 0) continue;
            int32_t open = 0, shared = 0;
            const int32_t beside[] = {around(x - 1, z), around(x + 1, z), around(x, z - 1), around(x, z + 1)};
            for (const int32_t one : beside) {
                if ((one ^ own) & ~GOES) open++;
                else if (one >= 0) shared++;
            }
            const auto design = [&] { return in<void *>(other<THING>(in<uint8_t *>(self, THINGS) + (own & ~GOES) * THING_SIZE, 4), DESIGN); };
            cost += in<int32_t>(design(), OPEN_COST) * open;
            cost += in<int32_t>(design(), SHARED_COST) * shared;
        }
    freed(all);
    return cost;
}

// ---- 0xbab1b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall gate_tried(uint8_t *self, int32_t x, int32_t z, uint32_t corner) {   // in the fence by the corner of a square, as wide as it is: shown there with its cost, when it fits
    g_repeats_zzzzu++;
    enum : uint32_t { SHOWN = 0x12c, COST = 0x130, WAY = 0x134, AT_X = 0x138, AT_Z = 0x13c, MANY = 0x140, SOUNDS = 0x1313c60, COST_SO_FAR = 0x64, OWN_COST = 0xf8 };
    enum Way : uint32_t { WEST, SOUTH, EAST, NORTH };
    struct Square { int32_t which; uint32_t unknown4[5]; };
    struct Grid { uint32_t unknown0[0x19]; int32_t wide, high; const Square *all; };
    static_assert(offsetof(Grid, wide) == 0x64 && offsetof(Grid, all) == 0x6c);
    const auto grid = [] { return called<const Grid *>(0x491140); };
    const auto which_at = [&grid](int32_t x, int32_t z) {
        const Grid *const its = grid();
        return x < 0 || z < 0 || x >= its->wide || z >= its->high ? -1 : its->all[its->wide * z + x].which;
    };
    const auto is_free = [&which_at](int32_t x, int32_t z) { return which_at(x, z) < 0; };
    const int32_t half = in<int32_t>(self, MANY) / 2;
    if (x < half || x >= grid()->wide - half || z < half || z >= grid()->high - half) return 0;
    const int32_t which = which_at(x, z);
    if (which < 0) return 0;
    static const struct { int8_t x, z; } CORNERS[] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
    int32_t beside_x = x, beside_z = z;
    if (corner < 4) beside_x += CORNERS[corner].x, beside_z += CORNERS[corner].z;
    if (!is_free(beside_x, beside_z)) return 0;
    const uint32_t price = tell(0xb9c990, (void *)grid(), which);
    int32_t &at_x = in<int32_t>(self, AT_X), &at_z = in<int32_t>(self, AT_Z);
    bool is_along_z = false;
    if (which_at(beside_x, z) == which && is_free(x, beside_z)) {
        at_x = beside_x < x ? beside_x : x;
        at_z = z;
        in(self, WAY) = beside_z < z ? NORTH : SOUTH;
    } else {
        if (which_at(x, beside_z) != which || !is_free(beside_x, z)) return 0;
        at_x = x;
        at_z = beside_z < z ? beside_z : z;
        in(self, WAY) = beside_x < x ? WEST : EAST;
        is_along_z = true;
    }
    const int32_t many = in<int32_t>(self, MANY);
    if (many > 2) {
        int32_t &from = is_along_z ? at_z : at_x;
        from += 1 - many / 2;
        for (int32_t i = 0; i < many; i++) {
            const int32_t one = from + i;
            if ((is_along_z ? which_at(x, one) : which_at(one, z)) != which) return 0;
            if ((is_along_z ? which_at(beside_x, one) : which_at(one, beside_z)) != -1) return 0;
        }
    }
    tell(0xbb0d30, in<void *>(self, SHOWN), in(self, WAY), at_x, at_z, in(self, MANY), 1u, price);
    const uint32_t so_far = in(one_of(SOUNDS, 0x88, 0x8dd190), COST_SO_FAR), cost = ask(in<void *>(self, SHOWN), OWN_COST) + so_far;
    void *&shown = in<void *>(self, COST);
    if (!shown) shown = made_in(0x120, 0x6c3050, 0u, 0u, 0u);
    tell(0x6c2e80, shown, cost);
    return 1;
}

// ---- 0x86e1d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall proxy_named(uint8_t *self, Text *to, uint32_t how) {   // for whoever looks for faults, with what it shows
    g_repeats_zzzzu++;
    enum : uint32_t { SHOWS = 4 };
    Text name(wide_text("SceneryItemVisualProxy"));
    if (in(self, SHOWS)) {
        {
            const Text line(wide_text("\n"));
            added(name.block, line.block);
        }
        Text its;
        added(name.block, *tell<const Block *>(0x865c40, in<void *>(self, SHOWS), &its, how));
    }
    to->block = name.shared();
    return to;
}

// ---- 0x498ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall room_in_set(uint8_t *self, int32_t *set, uint32_t *place) {   // the first with any left, or one more of them
    g_repeats_zzzzu++;
    enum : uint32_t { FORM = 4, EACH = 8, SETS = 0x10, LOOKS = 0x13d0e04 };
    struct Set {
        uint32_t points;
        void *shown;
        uint8_t is_changed, unknown9[3];
        uint32_t *left;
        int32_t left_many;
        uint32_t none[3];
    };
    struct Sets { Set *all; int32_t many; };
    static_assert(sizeof(Set) == 0x20);
    Sets &sets = in<Sets>(self, SETS);
    const auto taken = [&](int32_t i, Set &its) {
        *set = i;
        *place = its.left[its.left_many - 1];
        its.left_many--;
    };
    for (int32_t i = 0; i < sets.many; i++)
        if (sets.all[i].left_many > 0) return taken(i, sets.all[i]);
    tell(0x498210, &sets, sets.many + 1);
    Set &its = sets.all[sets.many - 1];
    Text name(wide_text("SIOpaqueText"));
    its.points = ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfcd30)(2, in(self, FORM), in(self, FORM), 1, 0);
    void *shown = memory(0x44);
    if (shown) {
        const Text narrow(made_by(0xbcfb10, letters_of(name.block)));
        void *const looks = at<void *>(LOOKS);
        const uint32_t points = of(0xbfc470, (void *)(uintptr_t)its.points);
        shown = tell<void *>(0xbe6b70, shown, tell(0xbdf160, looks, &narrow), points);
        its.shown = shown;
    } else its.shown = nullptr;
    for (uint32_t &one : its.none) one = 0;
    its.is_changed = 0;
    its.left = (uint32_t *)room_for_many(in(self, EACH) * 4);
    its.left_many = 0;
    for (int32_t i = in<int32_t>(self, EACH) - 1; i >= 0; i--) its.left[its.left_many++] = i;
    taken(sets.many - 1, its);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x91e410[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0xf6, 0x46, 0x40, 0x01, 0x0f, 0x84, 0xfa, 0x01};
REWRITE("RepeatsZZZZU::HeightsPutBack", 0x91e410, first_0x91e410, (&heights_put_back), &g_repeats_zzzzu);
static const uint8_t first_0xa38ae0[] = {0x6a, 0xff, 0x68, 0xb6, 0xdc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::RowsMadeAgain", 0xa38ae0, first_0xa38ae0, (&rows_made_again), &g_repeats_zzzzu);
static const uint8_t first_0x9bc930[] = {0x6a, 0xff, 0x68, 0x46, 0x31, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::ParticlesCounted", 0x9bc930, first_0x9bc930, (&particles_counted), &g_repeats_zzzzu);
static const uint8_t first_0xc07750[] = {0x6a, 0xff, 0x68, 0x75, 0xef, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::RendererEnded", 0xc07750, first_0xc07750, (&renderer_ended), &g_repeats_zzzzu);
static const uint8_t first_0x723e50[] = {0x6a, 0xff, 0x68, 0x6b, 0xc0, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::SetsMadeAgain", 0x723e50, first_0x723e50, (&sets_made_again), &g_repeats_zzzzu);
static const uint8_t first_0xa052e0[] = {0x6a, 0xff, 0x68, 0x87, 0x8a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::SavedChoiceMade", 0xa052e0, first_0xa052e0, (&saved_choice_made), &g_repeats_zzzzu);
static const uint8_t first_0x729640[] = {0x6a, 0xff, 0x68, 0x96, 0xc2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::PathWatched", 0x729640, first_0x729640, (&path_watched), &g_repeats_zzzzu);
static const uint8_t first_0x45fad0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3e, 0xb9, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZU::PathFromHere", 0x45fad0, first_0x45fad0, (&path_from_here), &g_repeats_zzzzu);
static const uint8_t first_0x8da980[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfb, 0x7e, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZU::LitThingsShown", 0x8da980, first_0x8da980, (&lit_things_shown), &g_repeats_zzzzu);
static const uint8_t first_0x677d40[] = {0x6a, 0xff, 0x68, 0x5d, 0x90, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::GroupsListed", 0x677d40, first_0x677d40, (&groups_listed), &g_repeats_zzzzu);
static const uint8_t first_0xabe3c0[] = {0x6a, 0xff, 0x68, 0x53, 0x85, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::PoolEdgesPut", 0xabe3c0, first_0xabe3c0, (&pool_edges_put), &g_repeats_zzzzu);
static const uint8_t first_0xca2f10[] = {0x6a, 0xff, 0x68, 0x45, 0x47, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::FilesSought", 0xca2f10, first_0xca2f10, (&files_sought), &g_repeats_zzzzu);
static const uint8_t first_0xb71e30[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xda, 0x74, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZU::ReleaseAsked", 0xb71e30, first_0xb71e30, (&release_asked), &g_repeats_zzzzu);
static const uint8_t first_0xc6a720[] = {0x6a, 0xff, 0x68, 0xb7, 0x2e, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::TitledRowMade", 0xc6a720, first_0xc6a720, (&titled_row_made), &g_repeats_zzzzu);
static const uint8_t first_0xb9dee0[] = {0x6a, 0xff, 0x68, 0x88, 0xa7, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::EdgesCost", 0xb9dee0, first_0xb9dee0, (&edges_cost), &g_repeats_zzzzu);
static const uint8_t first_0xbab1b0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x06, 0xbc, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZU::GateTried", 0xbab1b0, first_0xbab1b0, (&gate_tried), &g_repeats_zzzzu);
static const uint8_t first_0x86e1d0[] = {0x6a, 0xff, 0x68, 0x37, 0x24, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::ProxyNamed", 0x86e1d0, first_0x86e1d0, (&proxy_named), &g_repeats_zzzzu);
static const uint8_t first_0x498ec0[] = {0x6a, 0xff, 0x68, 0x92, 0xf7, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZU::RoomInSet", 0x498ec0, first_0x498ec0, (&room_in_set), &g_repeats_zzzzu);
