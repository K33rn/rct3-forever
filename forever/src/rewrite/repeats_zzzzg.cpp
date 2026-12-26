// More functions that ask what a thing refers to: things kept in the first free place, windows given their texts and rows, rides read from their files, a pool's
// tiles, an animal's state said, fences tried tile by tile.
#include "exact_math.h"
#include "in_place_call.h"
#include "referred.h"
#include "slide_edges.h"

namespace {

volatile long g_repeats_zzzzg;

enum : uint32_t { LARGEST = 0x7f7fffff, ONE = 0x3f800000, ATTRACTION_TEXTS = 0x12f4c04, PALE_BLUE = 0xffe5e5ff, BLACK = 0xff000000, NEW_CHILD = 6, NOT_YET_SHOWN = 0x400000 };

Block wide_or_empty(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }
Block bytes_or_empty(const char *letters) { return letters ? made_by(0xbcfb10, letters) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
void through(void *to, const void *from) { *(volatile uint32_t *)to = *(const volatile uint32_t *)from; }
char *ended(Block &text) {   // a text in bytes, with a zero after it
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
void added(Block &text, const Block &more) {   // (no further than its end)
    const uint32_t many = more->length;
    room_for(text, text->length + many + 1);
    const uint16_t *const from = more->wide;
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
Block held_too(const Block &its) {
    its->holders++;
    return its;
}
void put_for(Block &text, const Block &mark, const Block &what) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text, &mark, &what); }
void listed(void *list, void *what) {   // first in it
    Node *const node = (Node *)memory(sizeof(Node)), *const head = (Node *)list;
    node->value = what;
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}
void child_kept(uint8_t *child, void *window, void *children) {   // (it is not to be shown before it is laid out)
    in(child, 0x94) &= ~NOT_YET_SHOWN;
    tell(0x6b1330, child, NEW_CHILD, window);
    listed(children, child);
}
const uint32_t HOLDER = 0x1c;
template <uint32_t ID> int32_t first_free(uint8_t *self, uint32_t all, int32_t many) {
    int32_t i = 0;
    while (i < many && other<ID>(in<uint8_t *>(self, all) + i * HOLDER, 0)) i++;
    return i;
}

// ---- 0x5bab50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
using Unused = uint32_t;
uint32_t *__thiscall attributes_set(uint32_t *self, const uint32_t *place, const uint32_t *colour, const uint32_t *upright, const uint32_t *across, Unused, Unused, Unused, Unused, Unused, Unused, Unused, Unused, Unused, Unused, Unused, Unused) {
    g_repeats_zzzzg++;   // four things of each point, and in what order they are given to the card
    enum : uint32_t { ORDER = 0x12f5580, IS_MADE = 0x12f55a8, NONE = 0xffff };
    self[1] = *place, self[2] = *colour, self[3] = *upright, self[4] = *across;
    if (!(at(IS_MADE) & 1)) {
        at(IS_MADE) |= 1;
        ((void(__stdcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0x402b90)(ORDER, 2, 0x10, 0x413d70);
        uint16_t kinds[17] = {6, 2, 2, 4};
        for (uint32_t i = 4; i < 17; i++) kinds[i] = NONE;
        tell(0x4152a0, (void *)(uintptr_t)ORDER, kinds);
    }
    self[0] = ORDER;
    return self;
}

// ---- 0x803040 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct FileRead {
    void *file;
    int32_t at;
    uint32_t unknown[2];
    int32_t size;
    uint8_t read[0x8000];
    explicit FileRead(const Block &path) { tell(0x809430, this, &path); }
    FileRead(const FileRead &) = delete;
    ~FileRead() { of(0x809410, this); }
    void close() {
        of(0xbe5360, file);
        at = size;
    }
};
struct ThingsRead {   // what a file has in it, by name
    uint32_t room[9];
    ThingsRead(FileRead &from, const char *name) { tell(0x801a00, this, &from, name); }
    ThingsRead(const ThingsRead &) = delete;
    ~ThingsRead() { of(0x8029a0, this); }
};
void *__fastcall thing_read(const Block *path, Block *name) {   // from a file; a file that cannot be read is said
    g_repeats_zzzzg++;
    enum : int32_t { CANNOT_BE_READ = 2 };
    FileRead file(*path);
    if (file.at >= file.size) {
        file.close();
        return nullptr;
    }
    if (((int32_t(__fastcall *)(void *, uint8_t, uint32_t, uint32_t, uint32_t))0x801fe0)(&file, 0, 0, 0, 0) == CANNOT_BE_READ) {
        Text says;
        says.block = words_of(GameTextRef("ManagedObject_Unloadable"));
        {
            const Text mark(wide_text("%NAME%"));
            put_for(says.block, mark.block, *path);
        }
        void *const box = new_box(0);
        const Block start = wide_text(""), title = wide_text("");
        box_asks(box, says.shared(), title, nullptr, ONE_BUTTON, start);
        return nullptr;
    }
    const ThingsRead all(file, ended(*name));
    FileRead *const from = &file;
    void *const thing = tell<void *>(0x801ae0, (void *)&all, &from, ended(*name));
    if (thing) made_known(thing);
    file.close();
    return thing;
}

// ---- 0x566cd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_stops_for(uint8_t *self, const uint32_t *place) {   // what is on its line where it is going
    g_repeats_zzzzg++;
    struct Stop { uint32_t unknown[4], from; uint8_t *line; uint32_t what, unknown1c; };
    enum : uint32_t { STATE = 0x60, SPEED_FROM = 0x68, SPEED = 0x70, WHAT = 0x228, STOPS = 0x14c, MANY = 0x150, SET_STATE = 0x34 };
    enum State : uint32_t { STOPPED = 0xa, LEAVES = 0x34, LEAVING = 0xd, STOPPING = 0x10 };
    if (in(self, STATE) == STOPPED) return;
    for (int32_t i = 0; i < in<int32_t>(of<void *>(0x564420, self), MANY); i++) {
        const Stop &stop = in<Stop *>(other<LINE>(self, 0xd8), STOPS)[i];
        if (!((uint8_t(__stdcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0x59a1e0)(place[1], in(self, SPEED_FROM), in(self, SPEED), stop.from)) continue;
        if (in(self, STATE) == LEAVES) {
            uint8_t *const line = stop.line;
            ask(self, SET_STATE, (uint32_t)LEAVING);
            in<float>(self, SPEED) = (float)of<int32_t>(0x5c0120, line);
        } else {
            in(self, WHAT) = stop.what;
            ask(self, SET_STATE, (uint32_t)STOPPING);
            in(self, SPEED) = 0;
        }
        return;
    }
}

// ---- 0x98e9a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sky_looks_at(uint8_t *self, void *what, uint8_t keeps_place) {
    g_repeats_zzzzg++;
    enum : uint32_t { SKY = 0x13429a8, SHOWN = 0x1341354, RATE = 4, LOOKED_AT = 0x40, PLACE = 0x60, FROM = 0x210, HAS_OWN = 0x214, LAST = 0x260, SKYS_PLACE = 0x48, SKYS_OWN = 0x200, SKYS_RATE = 0x40 };
    const auto sky = [] {
        uint8_t *const its = at<uint8_t *>(SKY);
        return its ? its : singleton<uint8_t *>(0xa63450);
    };
    kept_anew(self + LOOKED_AT, 0xf7ff18, what, 0x98bc00);
    self[HAS_OWN] = in(other<SHOWN>(self, LOOKED_AT), 0x94) != 0;
    if (!keeps_place) {
        uint8_t *const its = sky(), *const place = in<uint8_t *>(its, SKYS_PLACE);
        in<uint8_t *>(self, FROM) = place ? place : its + SKYS_OWN;
    }
    of(0x98bc80, self);
    in<uint8_t *>(sky(), SKYS_PLACE) = self + PLACE;
    uint32_t rates[6];
    of(0xcdb780, rates);
    tell(0xcdb7b0, rates, 0u, 0u);
    ask(self + RATE, 0, rates);
    ask(sky() + SKYS_RATE, 0, rates);
    in<float>(self, LAST) = -1;
}

// ---- 0x4b8e10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct RowLook { uint32_t made, gap, colour, other, ended_by, other_is; };   // a colon and two colours, kept from the first time on
void looks_made(const RowLook &row) {
    uint32_t &made = at(row.made);
    if (!(made & 1)) {
        made |= 1;
        at<Block>(row.gap) = wide_text(":");
        ((void(__cdecl *)(uint32_t))0xddc870)(row.ended_by);
    }
    if (!(made & 2)) made |= 2, at(row.colour) = BLACK;
    if (!(made & 4)) made |= 4, at(row.other) = row.other_is;
}
// the row of a dialog that says one thing of an attraction
void *said_of(const RowLook &row, const char *label, const Block &what, uint32_t which, void *whose, float gap, uint32_t is_set) {
    void *const room = memory(0xe4);
    if (!room) return nullptr;
    void *value = memory(0x170);
    if (value) {
        struct { uint32_t which; void *whose; } given = {which, whose};
        value = (void *)(uintptr_t)call_in_place(0x4d14b0, value, 0x20, [](uint8_t *area, void *context) {
            const auto &its = *(const decltype(given) *)context;
            uint32_t *const words = (uint32_t *)area;
            in_place::reference_to(words + 3, its.whose);
            words[0] = words[1] = 0, words[2] = its.which;
        }, &given);
    }
    const Text start(wide_text(label));
    Text whole;
    const Bytes name(*joined(start.block, &whole.block, what));
    uint32_t found[16];
    void *const its = tell<void *>(0x6159a0, room, tell<void *>(0x410c90, found, &name, (uint32_t)ATTRACTION_TEXTS, 1u), value, row.gap, gap, row.colour, row.other, is_set, 0u, 0u);
    of(0xbd1880, found);
    return its;
}
void *__stdcall customers_row(const Block *what, uint32_t which, void *whose) {
    g_repeats_zzzzg++;
    static const RowLook ROW = {0x12f4ba0, 0x12f4b9c, 0x12f4b98, 0x12f4b94, 0xf15590, PALE_BLUE};
    looks_made(ROW);
    return said_of(ROW, "AttractionCustomersDialogLabel_", *what, which, whose, 7, 0);
}

// ---- 0x687ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__stdcall folder_named(Block *to, Block given) {   // as people read it, when the game has a text for it
    g_repeats_zzzzg++;
    Text name(given);
    Text key(wide_text("DirectoryName_"));
    for (uint32_t i = 0; i < name.block->length; i++) {
        const uint16_t letter = own_letter(name.block, i);
        if (letter == ' ' || letter == '\'') continue;
        const uint32_t end = key.block->length;
        room_for(key.block, end + 2);
        key.block->wide[end] = letter;
        key.block->wide[end + 1] = 0;
        key.block->length = end + 1;
    }
    const GameTextRef found{Bytes(key.block)};
    *to = tell<uint8_t>(0xbd1420, (void *)&found, 0u) ? words_of(found) : name.shared();
    return to;
}

// ---- 0x6dca90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall prize_said(uint8_t *self, Block *to) {   // what is to be earned, and how much
    g_repeats_zzzzg++;
    enum : uint32_t { MONEY = 0x1305f88, MUCH = 0x70 };
    Text says(no_wide_text());
    {
        Text label;
        text_shared(says.block, *tell<const Block *>(0x6dc920, (void *)(uintptr_t)MONEY, &label));
    }
    add_letters(says.block, ": ");
    {
        Text much;
        added(says.block, *((const Block *(__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&much.block, in(self, MUCH), 0));
    }
    *to = says.handed_over();
    return to;
}

// ---- 0xaaf4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_tile_shaped(uint8_t *self) {   // by what is around it
    g_repeats_zzzzg++;
    enum : uint32_t { POOL_WHOLE = 0x13ce3d8, AROUND = 0x114, WHAT = 0x120, X = 0x128, Y = 0x12c, ABOVE = 0x138, HOW = 0x140, IS_SET = 0x141, WHOLE = 0x160, SHAPE = 0x288, IS_PLAIN = 0x289, SHAPES = 0xf92cc0, LISTS = 0x13cdfe4 };
    enum : uint8_t { SIDE = 2, CORNER = 3, OTHER_CORNER = 4, INSIDE = 5, ALONE = 6, KIND = 7 };
    enum : uint32_t { STEPS = 1, IS_TURNED = 2, RAIL = 4, STEPS_AT_CORNER = 1 << 8, RAIL_AT_SIDE = 1 << 9, PLAIN = 1 << 10, NOTHING = 3 << 10 };
    self[IS_SET] = 0;
    if (in(self, WHAT)) return;
    const uint8_t around = tell<uint8_t>(0xabdec0, other<POOL_WHOLE>(self, WHOLE), in(self, X), in(self, Y), in(self, ABOVE));
    in(self, AROUND) = around;
    in(self, SHAPE) = at<uint32_t[256]>(SHAPES)[(uint8_t)~around];
    uint32_t &how = in(self, HOW);
    uint8_t &shape = self[SHAPE];
    const auto kind = [&shape] { return shape & KIND; };
    if (kind() == CORNER || kind() == OTHER_CORNER) shape = (shape & ~KIND) | (how & IS_TURNED ? OTHER_CORNER : CORNER);
    if (how & RAIL && kind() == SIDE) how |= RAIL_AT_SIDE;
    if (how & STEPS && kind() == OTHER_CORNER) how |= STEPS_AT_CORNER;
    if (self[IS_PLAIN]) how &= ~(RAIL_AT_SIDE | STEPS_AT_CORNER);
    if (kind() >= SIDE && kind() <= OTHER_CORNER && !(how & STEPS)) how |= PLAIN;
    if (kind() == INSIDE || kind() == ALONE) how |= NOTHING;
    if (!(how & RAIL_AT_SIDE) && !at<uint8_t *>(LISTS)[0x2c]) how &= ~RAIL;
}

// ---- 0xb73cf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall herd_joined(uint8_t *self, void *who) {
    g_repeats_zzzzg++;
    enum : uint32_t { ALL = 0xb0, MANY = 0xb4 };
    const int32_t i = first_free<0x13ce714>(self, ALL, in<int32_t>(self, MANY));
    if (i >= in<int32_t>(self, MANY)) tell(0xb730d0, self + ALL, i + 1);
    kept_anew<true>(in<uint8_t *>(self, ALL) + i * HOLDER, 0xf98100, who, 0xb153b0);
}

// ---- 0xb7fd50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall animal_line_said(uint8_t *self, Block *to) {
    g_repeats_zzzzg++;
    enum Line : uint32_t { NAME, STATE, RESCUED, PLACE, PLACE_IN_FULL };
    enum : uint32_t { WHOSE = 0x11c, LINE_SAID = 0x114, CALLED = 0xb8, IS_RESCUED = 0xfe };
    uint8_t *const animal = part_of(self + WHOSE, ANIMAL);
    if (!animal) {
        *to = no_wide_text();
        return to;
    }
    switch (in<Line>(self, LINE_SAID)) {
    case NAME: ask(animal + CALLED, 0, to); break;
    case STATE: tell(0xb37860, animal, to); break;
    case RESCUED:
        if (!animal[IS_RESCUED]) {
            *to = wide_text("");
            break;
        }
        {
            const Text close(wide_text(")"));
            const GameTextRef its("WildAnimal_Rescued");
            const Text open(wide_text("("));
            Text whole;
            joined(*tell<const Block *>(0x4420e0, (void *)&open, &whole, its.chars), to, close.block);
        }
        break;
    case PLACE: tell(0xb37f70, animal, to, 0u, 0u, 0u); break;
    case PLACE_IN_FULL: tell(0xb37f70, animal, to, 1u, 1u, 1u); break;
    default: *to = no_wide_text();
    }
    return to;
}

// ---- 0xc575d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall search_begun(uint8_t *self, const Block *folder, const Block *kind) {   // the files of a kind in a folder
    g_repeats_zzzzg++;
    in(self, 0) = 0xfb74a8;
    const Text slash(made_by(0xbcfb10, "\\")), start(held_too(*folder));
    Text path, whole;
    Block &every = *tell<Block *>(0x7fbff0, tell<void *>(0x7fbff0, (void *)&start, &path, &slash), &whole, kind);
    in(self, 4) = ((uint32_t(__cdecl *)(const char *, void *))0xde0c48)(ended(every), self + 8);
    self[0x120] = 0;
    return self;
}

// ---- 0xb72be0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall animal_path(uint8_t *self, Block *to) {   // (a part of what has it)
    g_repeats_zzzzg++;
    enum : uint32_t { WHOSE = 0xa0, CALLED = 0xb8, KIND = 0x298, WHOLE = 0x18 };
    if (!other<ANIMAL>(self, WHOSE)) {
        *to = wide_text("");
        return to;
    }
    Text file;
    const Block *const its_file = tell<const Block *>(0xb6fe70, self - WHOLE, &file, in(self, KIND));
    const Text slash(wide_text("\\"));
    Text name, path;
    joined(*joined(*ask<const Block *>(other<ANIMAL>(self, WHOSE) + CALLED, 0, &name), &path.block, slash.block), to, *its_file);
    return to;
}

// ---- 0x86f3e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall group_window_made(uint8_t *self, uint32_t shows, const uint16_t *title, uint32_t how) {
    g_repeats_zzzzg++;
    enum : uint32_t { VIEW = 0, WINDOW = 4, WHOSE = 0x10 };
    void *const view = memory(0x168);
    in<void *>(self, VIEW) = view ? tell<void *>(0x86f050, view, 0u, 0u, 0u) : nullptr;
    void *const window = memory(0x2d0);
    in<void *>(self, WINDOW) = window ? tell<void *>(0x814480, window, 0u, 0u, in<void *>(self, VIEW), 0x233u) : nullptr;
    in<void *>(self, WHOSE) = self;
    {
        const Text name(wide_text("Obj_Group"));
        ((void(__fastcall *)(void *, uint32_t, const Text *))0x61b7a0)(in<void *>(self, WINDOW), how, &name);
    }
    if (title) {
        void *const its_window = in<void *>(self, WINDOW);
        const Text its(wide_or_none(title));
        tell(0x6ae070, its_window, &its);
    }
    tell(0x67b3c0, in<void *>(self, WINDOW), shows, 0u);
    tell(0x67a7a0, in<void *>(self, WINDOW), 1u);
    return self;
}

// ---- 0xac5390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall choice_added(uint8_t *self, uint8_t *what) {   // (a part of the window)
    g_repeats_zzzzg++;
    enum : uint32_t { NAME = 0xb4, WINDOW = 0xd8, TOLD = 4, CHILDREN = 0x18, SCOPE = 0x13ce404 };
    const Text name(held_too(in<Block>(what, NAME)));
    uint8_t *made = (uint8_t *)memory(0x15c);
    if (made) {
        Text full;
        made = tell<uint8_t *>(0xac4ef0, made, 0u, tell<void *>(0x6a39d0, &full, &name, self - WINDOW, at(SCOPE)), what, in(self, TOLD));
    }
    child_kept(made, self - WINDOW, in<void *>(self, CHILDREN));
}

// ---- 0x534970 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall design_given(uint8_t *self, void *who, uint8_t *design, uint8_t is_told) {   // who is asked, and what is made of the design for it
    g_repeats_zzzzg++;
    enum : uint32_t { PLACE = 0x40, WHOSE = 0x94, HOLDS = 0x84, TOLD = 0x1a8, HOW = 0xe4, NEEDS_NOTHING = 1 << 13, STYLE = 0xc0, IS_TOLD = 0x120 };
    void *const one = tell<void *>(0x532e30, self, who);
    of(0x557bd0, one);
    tell(0x559af0, one, 0u);
    tell(0x55ac90, one, design);
    if (design) {
        tell(0x84b150, design + PLACE, self);
        const auto ride = [design] { return other<ATTRACTION>(design, WHOSE); };
        tell(0x860530, in<void *>(ride(), HOLDS), self ? self + TOLD : nullptr);
        {
            void *const holds = of<void *>(0x830210, ride());
            uint32_t reference[5];
            in_place::reference_to(reference, self);
            tell(0x530f40, holds, reference);
            of(0x40f730, reference);
        }
        void *const made = ((void *(__fastcall *)(void *, void *))0x737a70)(self, who);
        tell(0x559af0, one, made);
        uint32_t shows = 0;
        if (!(in(self, HOW) & NEEDS_NOTHING)) {
            struct { uint32_t table, style, found; } asked = {0xf37da4, in(of<void *>(0x827eb0, ride()), STYLE), 0};
            tell(0x87f320, singleton(0x8839b0), &asked);
            shows = asked.found;
        }
        tell(0x737ce0, made, shows);
    }
    if (is_told) ask(self, IS_TOLD);
    tell(0x5590a0, tell<void *>(0x532e30, self, who), self);
    tell(0x559140, tell<void *>(0x532e30, self, who), self);
}

// ---- 0x830380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_kept_at_seat(uint8_t *self, uint8_t *what) {   // and put where the seat is
    g_repeats_zzzzg++;
    enum : uint32_t { SEATS = 0x84, KEPT = 0x174, SEAT_KEPT = 0x190, TURNED = 0x50 };
    if (!what) {
        reference(self, KEPT).let_go();
        return;
    }
    if (in<int32_t>(self, SEAT_KEPT) < 0) return;
    {
        uint32_t its[7];
        tell(0x82e160, its, what);
        tell(0x82e010, self + KEPT, its);
        of(0x40f730, its);
    }
    struct Placed { uint32_t rows[16]; };
    alignas(16) Placed room;
    uint8_t *const seats = in<uint8_t *>(self, SEATS);
    in<Placed>(what, TURNED) = *ask<const Placed *>(seats + 8, 8, &room, in(self, SEAT_KEPT));
}

// ---- 0xcab9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall struct_editor_made(uint8_t *self) {   // a frame in a frame, what is edited in the inner one
    g_repeats_zzzzg++;
    enum : uint32_t { HOLDS = 0xbc, OVER = 0xe0, EDITED = 0xe4, INNER = 0xe8, IS_FRAMED = 0xf0 };
    const auto framed = [](void *room, const Text &title, void *inside, uint32_t how, uint32_t colour) {
        const float none[2] = {0, 0};
        return tell<void *>(0xc699c0, room, &title, inside, none, how, 1.0f, 0u, colour, 0u);
    };
    of(0xc63700, self);
    ask(self, HOLDS, in(self, OVER));
    if (!self[IS_FRAMED]) return;
    {
        Text inner_title, title;
        void *outer = memory(0xf0);
        if (outer) {
            void *inner = memory(0xf0);
            if (inner) {
                inner_title.block = wide_text("Struct border2");
                uint32_t colour;
                const float grey = 32 / 255.0f;
                tell(0x402bf0, &colour, grey, grey, grey);
                inner = framed(inner, inner_title, nullptr, 0x1a0, colour);
            }
            title.block = wide_text("StructEditor");
            in<void *>(self, INNER) = inner;
            outer = framed(outer, title, inner, 0x10, 0xff202020);
        }
        ask(self, HOLDS, outer);
    }
    ask(in<void *>(self, INNER), HOLDS, in(self, EDITED));
}

// ---- 0xb9dae0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct WaysTried {   // places by how high they are
    uint32_t room[0x10a];
    uint32_t low;
    float high;
    uint32_t more[8];
    WaysTried() { of(0xb9cd60, this); }
    WaysTried(const WaysTried &) = delete;
    ~WaysTried() { of(0xb9cde0, this); }
};
struct PlacesFound {   // (a list with two ends)
    Node first, last;
    PlacesFound() : first{&last, nullptr, nullptr}, last{nullptr, &first, nullptr} {}
    PlacesFound(const PlacesFound &) = delete;
    ~PlacesFound() { of(0xb9d0d0, this); }
};
void __thiscall fences_tried(uint8_t *self, int32_t from_x, int32_t from_y, int32_t to_x, int32_t to_y, uint8_t only_owned) {   // where one can go from tile to tile
    g_repeats_zzzzg++;
    struct Tile { uint8_t unknown[0x14], sides, how, unknown16[2]; };
    struct Ground { uint8_t unknown[0x12], how, unknown13[5]; };
    struct Asked { uint32_t table, unknown[0x40], first; int32_t many; };
    enum : uint32_t { WIDE = 0x64, TILES = 0x6c, LAND = 0x1311650, GROUND = 0x54, SCENERY = 0x13ceee8, WAYS = 0x12f4634 };
    enum : uint8_t { IS_FREE = 2, IS_OWNED = 8, SIDES = 0xf };
    if (!at<void *>(LAND)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), 0x5au, 0x5au);
    }
    uint8_t *const land = at<uint8_t *>(LAND);
    made_known(land);
    uint8_t *const ground = in<uint8_t *>(land, GROUND);
    const auto ways = [] {
        void *&its = at<void *>(WAYS);
        if (!its) {
            void *const room = memory(0x24);
            its = room ? of<void *>(0x48a400, room) : nullptr;
        }
        return its;
    };
    WaysTried tried;
    PlacesFound places;
    for (int32_t x = from_x; x <= to_x; x++)
        for (int32_t y = from_y; y <= to_y; y++) {
            Tile &tile = in<Tile *>(self, TILES)[in<int32_t>(self, WIDE) * y + x];
            const auto is_free = [&] {
                if (only_owned && !(in<Ground *>(ground, 0x24)[ground[4] * (uint8_t)y + (uint8_t)x].how & IS_OWNED)) return false;
                tile.how |= IS_FREE;
                if (tile.sides & SIDES) return false;
                Asked asked;
                asked.table = 0xf9cd20, asked.first = 0, asked.many = 0;
                tell(0xb758e0, at<void *>(SCENERY), x, y, &asked);
                if (asked.many > 0) return false;
                const uint32_t all[2] = {~0u, ~0u}, those[2] = {0, 0x8000000};
                if (tell<int32_t>(0x48c7f0, ways(), x, y, those, all) > 0) return false;
                return !tell<uint8_t>(0xb9d990, self, x, y);
            };
            if (!is_free()) {
                tile.how &= ~IS_FREE;
                continue;
            }
            float low, high;
            tell(0x8bcf80, ground, x, y, &low, &high);
            through(&tried.low, &low);
            tried.high = (float)((Exact)*(const float *)0x10f29c0 + high);
            tell(0x48c620, ways(), x, y, &tried);
            tell(0xb9d130, &places, x, y);
        }
    tell(0xb9d240, self, &tried, &places, 2u, from_x, from_y, to_x, to_y);
}

// ---- 0x66db80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall design_file_shown(uint8_t *self) {   // the file chosen: what is known of the design, and its picture
    g_repeats_zzzzg++;
    enum : uint32_t { LIST = 0x184, SHOWN = 0x188, PATH = 0xc, HEADER = 0x12f5564, PICTURE = 0x12f55bc, ENDS = 0x13c, PICTURE_SHOWN = 0xe4, FIRST = 0xe8, SECOND = 0xec };
    uint8_t *const file = of<uint8_t *>(0x66a770, in<void *>(self, LIST));
    const auto read = [file](const char *name) {
        Text its(made_by(0xbcfb10, name));
        return ((uint8_t * (__fastcall *)(const void *, Block *))0x803040)(file + PATH, &its.block);
    };
    const auto part_kept = [](uint8_t *whole, uint32_t what) -> uint8_t * {
        if (!whole) return nullptr;
        uint8_t *const its = part_in(whole, what);
        if (!its) deleted(whole);
        return its;
    };
    const auto is_design = [file] { return file && !of<uint8_t>(0x66a580, file); };
    uint8_t *const header = part_kept(is_design() ? read("TrackedRideInstanceSaveHeader") : nullptr, HEADER);
    tell(0x66d5c0, in<void *>(self, SHOWN), header);
    if (header) {
        header[ENDS] = 1;
        deleted(header);
    }
    uint8_t *whole = nullptr;
    bool is_famous = false;
    if (is_design()) {
        whole = read("TrackedRidePreview");
        is_famous = tell<int32_t>(0xbd0960, file + PATH, "[Giga]Expedition GeForce.trk", 0u) != -1;
    }
    uint8_t *const picture = part_kept(whole, PICTURE), *const list = in<uint8_t *>(self, LIST);
    tell(0x6787b0, in<void *>(list, PICTURE_SHOWN), picture);
    const uint32_t shown = is_famous ? 0x6afc20 : 0x6b0990;
    of(shown, in<void *>(list, FIRST));
    of(shown, in<void *>(list, SECOND));
    deleted(picture);
}

// ---- 0x410180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall person_shown(uint8_t *self, uint32_t) {   // the window for someone, once
    g_repeats_zzzzg++;
    enum : uint32_t { WAITS = 8, WHO = 0xc, SHOWN = 0x12f503c };
    if (!self[WAITS] || !other<PERSON>(self, WHO)) return;
    if (void *const before = at<void *>(SHOWN)) ask(before, 0x20);
    if (void *const room = memory(0x2c8)) {
        void *const inner = memory(0x220);
        uint8_t *const its = inner ? tell<uint8_t *>(0x7afad0, inner, 0u) : nullptr;
        tell(0x503f60, room, 0u, 0u, other<PERSON>(self, WHO), its ? its + 0xc : nullptr);
    }
    self[WAITS] = 0;
    reference(self, WHO).let_go();
}

// ---- 0x7c58a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall heading_turned(uint8_t *self, uint8_t *to, float by) {   // as it goes over the ground, turned a bit further
    g_repeats_zzzzg++;
    enum : uint32_t { AHEAD_X = 0x3ac, AHEAD_Z = 0x3b0 };
    enum : int32_t { TURNS_BEFORE_SQUARED = 100 };
    alignas(16) Turned turned = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}, 0};
    const uint32_t ahead[4] = {in(self, AHEAD_X), 0, in(self, AHEAD_Z), 0};
    const float up[4] = {0, 1, 0, 0};
    squared(turned, ahead, up);
    turned.turns = 0;
    if (by != 0) {
        tell(0xbeddc0, &turned, by);
        if (++turned.turns > TURNS_BEFORE_SQUARED) {
            squared(turned, turned.rows[2], turned.rows[1]);
            turned.turns = 0;
        }
    }
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t c = 0; c < 3; c++) through(to + r * 0x10 + c * 4, &turned.rows[r][c]);
        in(to, r * 0x10 + 0xc) = LARGEST;
    }
    in<int32_t>(to, 0x30) = turned.turns;
}

// ---- 0xa3ee80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall namesake_kept(uint8_t *self, uint8_t *who) {   // the first person who has the name that is looked for
    g_repeats_zzzzg++;
    enum : uint32_t { GUEST = 0x12f4b34, NAME = 4, FOUND = 8, KIND = 0xbc, ITS_NAME = 0xb8, IS_GUEST = 3 };
    if (other<GUEST>(self, FOUND) || in(who, KIND) != IS_GUEST) return;
    const Block &name = *in<const Block *>(self, NAME), &its = in<Block>(who, ITS_NAME);
    const int32_t many = (int32_t)name->length;
    if (its->length != (uint32_t)many) return;
    const auto small = [](const Block &text, uint32_t i) { return ((int(__cdecl *)(int))0xdde005)(i < text->length ? text->wide[i] : 0); };
    for (int32_t i = 0; i < many; i++) {
        const int one = small(name, i);
        if (small(its, i) != one) return;
    }
    struct { uint32_t reference[5]; void *object; uint8_t is_kept; } kept;
    tell(0x40f6e0, &kept, who);
    kept.reference[0] = 0xf30b38, kept.object = who, kept.is_kept = 1;
    tell(0x4aa760, self + FOUND, &kept);
    of(0x40f730, &kept);
}

// ---- 0x881900 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall textures_gone(uint8_t *self) {   // those of a style that nothing else needs
    g_repeats_zzzzg++;
    struct Texture { uint32_t kind, unknown; uint32_t name, unknown2[2]; uint8_t *flic; };
    struct Style { uint32_t unknown[5]; int32_t many; Texture **textures; };
    enum : uint32_t { INFO = 0xcc, NAME = 0xb8, STYLES = 0x54, FILE_NAME = 0x64, PICTURES_MADE = 0x10ffa14, MANY = 0x44, FRAMES = 0x48 };
    enum Kind : uint32_t { PICTURE, MADE = 2, MOVING = 3 };
    const auto told = [self](uint32_t what) {
        const Text file(bytes_or_empty(in<const char *>(in<void *>(self, INFO), FILE_NAME)));
        const Bytes name(in<Block>(self, NAME));
        return tell<int32_t>(what, singleton(0x496040), &name, &file);
    };
    if (told(0x496aa0) == 1)
        if (const Style *const style = *in<const Style **>(in<void *>(self, INFO), STYLES)) {
            for (int32_t i = 0; i < style->many; i++) {
                Texture *const its = style->textures[i];
                if (its->kind == PICTURE) tell(0xcec0c0, singleton(0xcec500), its->name);
                else if (its->kind == MADE) tell(0x40be10, at<void *>(PICTURES_MADE), its);
                else if (its->kind == MOVING && its->flic && in<int32_t>(its->flic, MANY) > 0) {
                    void *const all = singleton(0xcec500);
                    tell(0xceb140, all, in(its->flic, FRAMES), in(its->flic, MANY));
                }
            }
            tell(0x85aca0, singleton(0x85bc70), style);
        }
    told(0x496a60);
}

// ---- 0x479d30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t *__thiscall rest_of_line_kept(uint32_t *self, int32_t *next, const char *const *words, int32_t many, int32_t which) {   // the words from here on, a space between
    g_repeats_zzzzg++;
    enum : uint32_t { KEPT = 0x12f0154 };
    if (which >= 0 && which < 2) {
        Block &line = at<Block>(KEPT + which * 8);
        let_go(line);
        line = wide_text("");
        while (*next < many) {
            const Text word(wide_or_empty(words[*next]));
            ++*next;
            Text spaced;
            added(line, *joined(word.block, &spaced.block, " "));
        }
        if (line->length) {
            Text most;
            text_shared(line, *part_of_text(line, &most.block, 0, (int32_t)line->length - 1));
        }
    }
    self[0] = 0xf270d4;
    self[1] = ~0u;
    return self;
}

// ---- 0xb12590 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall spelling_kept(uint8_t *self, uint8_t *what) {   // under its name, for what was there or where it is waited for; or it goes
    g_repeats_zzzzg++;
    struct Waits { uint32_t unknown[2]; uint8_t **where; uint32_t unknown0c[3]; Block name; };
    enum : uint32_t { WAITING = 0x40, MANY = 0x48, NAMES = 0x4c, KEPT = 0x54, HOW_MANY = 0x60, NAME = 0x44, WHERE = 0x48 };
    void *its = what;   // (also where the search leaves what it needs no more)
    const auto named = [&] {
        Text whole;
        const Bytes name(*tell<const Block *>(0xb10f80, what, &whole));
        tell(0xb12260, self + NAMES, &name, &its);
    };
    uint8_t **before = nullptr;
    {
        Text whole;
        const Bytes name(*tell<const Block *>(0xb10f80, what, &whole));
        uint32_t which;
        if (((uint8_t(__fastcall *)(const Text *, uint32_t, uint32_t, uint32_t *, void *))0xb117e0)(&name, in(self, NAMES), in(self, HOW_MANY), &which, &its)) before = in<uint8_t **>(self, KEPT) + which;
    }
    if (before) {
        uint8_t *const old = *before;
        of(0x8057d0, old, what);
        uint8_t **const where = in<uint8_t **>(old, WHERE);
        ask(old, 0, 1u);
        if (where) {
            *where = what;
            in<uint8_t **>(what, WHERE) = where;
        }
        named();
        return;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t compares = 0;
        const Waits &waits = in<Waits *>(self, WAITING)[i];
        if (tell(0xcd5260, &compares, &waits.name, what + NAME)) continue;
        uint8_t **const where = waits.where;
        *where = what;
        in<uint8_t **>(what, WHERE) = where;
        named();
        return;
    }
    deleted(what);
}

// ---- 0x72cbb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_ghost_shown(uint8_t *self) {   // what would be built; the same one stays
    g_repeats_zzzzg++;
    enum : uint32_t { TOOL = 0x60, TURNED = 0x88, SIDE = 0x89, LEVEL = 0xa4, GHOST = 0xa8, KIND = 0xcc };
    enum Of : uint32_t { ITS_TURNED = 0xa0, ITS_SIDE = 0xa4, ITS_LEVEL = 0xa8, IS_OTHER = 0xac, REFERS = 0xb8, COLOURS = 0xcc };
    enum Tool : uint8_t { STACKED = 2, WALLS = 5 };
    struct Colours { uint32_t all[3]; } colours = {};
    uint8_t is_other = 0;
    uint8_t *const kind = tell<uint8_t *>(0x71b500, singleton(0x40a010), self, &is_other), *const shown = part_of(self + GHOST + 4, ATTRACTION);
    if (shown) {
        made_known(shown);
        const int32_t level = in<int32_t>(self, LEVEL) - (self[TOOL] == STACKED ? 2 : self[TOOL] == WALLS ? 1 : 0);
        if (in(shown, 0x9c) == in(kind, KIND) && in(shown, IS_OTHER) == is_other && in<int32_t>(shown, ITS_LEVEL) == level && in(shown, ITS_TURNED) == self[TURNED] && in(shown, ITS_SIDE) == self[SIDE]) return;
        colours = in<Colours>(shown, COLOURS);
        of(0x72caf0, self);
    }
    if (!kind) return;
    uint8_t *const made = tell<uint8_t *>(0x71ba90, singleton(0x40a010), self, kind, (uint32_t)is_other);
    const auto refers = [](uint8_t *reference, void *to) {
        forget(reference);
        refer(reference, of<uint8_t *>(0x805700, to));
    };
    if (made) {
        refers(made + REFERS, self);
        if (shown) tell(0x82fb30, made, 0u, &colours);
    }
    refers(self + GHOST, made);
}

// ---- 0x8b2210 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall seat_taken(uint8_t *self, void *who) {   // one of four, if any is free
    g_repeats_zzzzg++;
    enum : uint32_t { SEATS = 0x7c, MANY = 4 };
    const int32_t i = first_free<MEMBER>(self, SEATS, MANY);
    if (i == MANY) return 0;
    kept_anew<true>(in<uint8_t *>(self, SEATS) + i * HOLDER, 0xf2cd44, who, 0x771dd0);
    return 1;
}

// ---- 0x719fd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall theme_added(uint8_t *self, void *holder, uint32_t how, uint8_t is_style) {   // one that may be shown, or any while shift is held
    g_repeats_zzzzg++;
    enum : uint32_t { STYLE = 0x130646c, THEME = 0x13063f0, MAY_BE_SHOWN = 0x40, NAME = 0xc0, CHILDREN = 0x13c, SHOWS_STYLES = 0x144, SCOPE = 0x1306254, SHIFT = 0x21 };
    Text name(no_wide_text());
    uint8_t *const its = part_of((uint8_t *)holder + 4, is_style ? STYLE : THEME);
    if (!its) return;
    if (!of<uint8_t>(0x981700, its + MAY_BE_SHOWN) && !tell<uint8_t>(0x43ffb0, singleton(0x440fd0), (uint32_t)SHIFT)) return;
    text_shared(name.block, in<Block>(its, NAME));
    uint8_t *made = (uint8_t *)memory(0x18c);
    if (made) {
        Text full;
        made = tell<uint8_t *>(0x7199a0, made, 0u, tell<void *>(0x6a39d0, &full, &name, self, at(SCOPE)), how, holder, (uint32_t)is_style);
    }
    child_kept(made, self, in<void *>(self, CHILDREN));
    self[SHOWS_STYLES] = is_style;
}

// ---- 0x4bdb80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__stdcall finances_row(const Block *what, const uint32_t *which, void *whose, float gap) {
    g_repeats_zzzzg++;
    static const RowLook ROW = {0x12f4bf8, 0x12f4bf4, 0x12f4bf0, 0x12f4bec, 0xf15660, BLACK};
    looks_made(ROW);
    const bool is_given = gap > 0;
    return said_of(ROW, "AttractionFinancesDialogLabel_", *what, *which, whose, is_given ? gap : 15, is_given);
}

// ---- 0xcd7bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall view_made(uint8_t *self) {   // looking ahead from nowhere
    g_repeats_zzzzg++;
    enum : uint32_t { PLACED = 0x120, PLACE = 0x150, SHOWS = 0x1a4, HAS = 0x1a6 };
    static const uint32_t NOTHING[] = {0x160, 0x164, 0x168, 0x170, 0x178, 0x17c, 0x180, 0x184, 0x19c};
    static const struct { uint32_t at; float is; } AMOUNTS[] = {{0x174, 1}, {0x188, 1}, {0x18c, 2000}, {0x190, 0.785398185f}, {0x194, 1.25f}, {0x198, 30}, {0x1a0, 1}};
    for (uint32_t i = 0x1c; i <= 0xbc; i += 0x20) in(self, i) = LARGEST;
    in(self, 0xd0) = 6;
    in(self, 0) = 0xf2dda4;
    uint8_t *const placed = self + PLACED;
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t c = 0; c < 4; c++) in(placed, r * 0x10 + c * 4) = c == 3 ? (uint32_t)LARGEST : c == r ? (uint32_t)ONE : 0;
    tell(0xbedac0, placed, placed + 0x20, placed + 0x10);
    in(self, PLACE) = 0;
    for (const uint32_t one : NOTHING) in(self, one) = 0;
    for (const auto &one : AMOUNTS) in<float>(self, one.at) = one.is;
    self[HAS] = self[HAS + 1] = 0;
    in<uint16_t>(self, SHOWS) = 0xffff;
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5bab50[] = {0x6a, 0xff, 0x68, 0x0e, 0x49, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::AttributesSet", 0x5bab50, first_0x5bab50, (&attributes_set), &g_repeats_zzzzg);
static const uint8_t first_0x803040[] = {0x6a, 0xff, 0x68, 0xc8, 0xc0, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::ThingRead", 0x803040, first_0x803040, (&thing_read), &g_repeats_zzzzg);
static const uint8_t first_0x566cd0[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0x83, 0x7e, 0x60, 0x0a, 0x0f, 0x84, 0x18, 0x01};
REWRITE("RepeatsZZZZG::TrainStopsFor", 0x566cd0, first_0x566cd0, (&train_stops_for), &g_repeats_zzzzg);
static const uint8_t first_0x98e9a0[] = {0x6a, 0xff, 0x68, 0xe8, 0xe1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::SkyLooksAt", 0x98e9a0, first_0x98e9a0, (&sky_looks_at), &g_repeats_zzzzg);
static const uint8_t first_0x4b8e10[] = {0x6a, 0xff, 0x68, 0x3e, 0x22, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::CustomersRow", 0x4b8e10, first_0x4b8e10, (&customers_row), &g_repeats_zzzzg);
static const uint8_t first_0x687ab0[] = {0x6a, 0xff, 0x68, 0x3a, 0xa7, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::FolderNamed", 0x687ab0, first_0x687ab0, (&folder_named), &g_repeats_zzzzg);
static const uint8_t first_0x6dca90[] = {0x6a, 0xff, 0x68, 0xd1, 0x3e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::PrizeSaid", 0x6dca90, first_0x6dca90, (&prize_said), &g_repeats_zzzzg);
static const uint8_t first_0xaaf4e0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x85, 0xc0, 0xc6, 0x86, 0x41};
REWRITE("RepeatsZZZZG::PoolTileShaped", 0xaaf4e0, first_0xaaf4e0, (&pool_tile_shaped), &g_repeats_zzzzg);
static const uint8_t first_0xb73cf0[] = {0x6a, 0xff, 0x68, 0x18, 0x77, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::HerdJoined", 0xb73cf0, first_0xb73cf0, (&herd_joined), &g_repeats_zzzzg);
static const uint8_t first_0xb7fd50[] = {0x6a, 0xff, 0x68, 0x81, 0x84, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::AnimalLineSaid", 0xb7fd50, first_0xb7fd50, (&animal_line_said), &g_repeats_zzzzg);
static const uint8_t first_0xc575d0[] = {0x6a, 0xff, 0x68, 0x23, 0x23, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::SearchBegun", 0xc575d0, first_0xc575d0, (&search_begun), &g_repeats_zzzzg);
static const uint8_t first_0xb72be0[] = {0x6a, 0xff, 0x68, 0xff, 0x75, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::AnimalPath", 0xb72be0, first_0xb72be0, (&animal_path), &g_repeats_zzzzg);
static const uint8_t first_0x86f3e0[] = {0x6a, 0xff, 0x68, 0x3c, 0x26, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::GroupWindowMade", 0x86f3e0, first_0x86f3e0, (&group_window_made), &g_repeats_zzzzg);
static const uint8_t first_0xac5390[] = {0x6a, 0xff, 0x68, 0xfc, 0x8c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::ChoiceAdded", 0xac5390, first_0xac5390, (&choice_added), &g_repeats_zzzzg);
static const uint8_t first_0x534970[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0xb2, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZG::DesignGiven", 0x534970, first_0x534970, (&design_given), &g_repeats_zzzzg);
static const uint8_t first_0x830380[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc8, 0xf5, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZG::CarKeptAtSeat", 0x830380, first_0x830380, (&car_kept_at_seat), &g_repeats_zzzzg);
static const uint8_t first_0xcab9c0[] = {0x6a, 0xff, 0x68, 0x9e, 0x53, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::StructEditorMade", 0xcab9c0, first_0xcab9c0, (&struct_editor_made), &g_repeats_zzzzg);
static const uint8_t first_0xb9dae0[] = {0x6a, 0xff, 0x68, 0x70, 0xa7, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::FencesTried", 0xb9dae0, first_0xb9dae0, (&fences_tried), &g_repeats_zzzzg);
static const uint8_t first_0x66db80[] = {0x6a, 0xff, 0x68, 0x66, 0x7b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::DesignFileShown", 0x66db80, first_0x66db80, (&design_file_shown), &g_repeats_zzzzg);
static const uint8_t first_0x410180[] = {0x6a, 0xff, 0x68, 0x36, 0x59, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::PersonShown", 0x410180, first_0x410180, (&person_shown), &g_repeats_zzzzg);
static const uint8_t first_0x7c58a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x60, 0x8b, 0x81, 0xac, 0x03, 0x00};
REWRITE("RepeatsZZZZG::HeadingTurned", 0x7c58a0, first_0x7c58a0, (&heading_turned), &g_repeats_zzzzg);
static const uint8_t first_0xa3ee80[] = {0x6a, 0xff, 0x68, 0x78, 0xe8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::NamesakeKept", 0xa3ee80, first_0xa3ee80, (&namesake_kept), &g_repeats_zzzzg);
static const uint8_t first_0x881900[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x76, 0x3d, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZG::TexturesGone", 0x881900, first_0x881900, (&textures_gone), &g_repeats_zzzzg);
static const uint8_t first_0x479d30[] = {0x6a, 0xff, 0x68, 0x7e, 0xd8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::RestOfLineKept", 0x479d30, first_0x479d30, (&rest_of_line_kept), &g_repeats_zzzzg);
static const uint8_t first_0xb12590[] = {0x6a, 0xff, 0x68, 0xd0, 0x0b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::SpellingKept", 0xb12590, first_0xb12590, (&spelling_kept), &g_repeats_zzzzg);
static const uint8_t first_0x72cbb0[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x57, 0x8d, 0x44, 0x24, 0x10, 0x8b, 0xe9, 0x50};
REWRITE("RepeatsZZZZG::SceneryGhostShown", 0x72cbb0, first_0x72cbb0, (&scenery_ghost_shown), &g_repeats_zzzzg);
static const uint8_t first_0x8b2210[] = {0x6a, 0xff, 0x68, 0x88, 0x53, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::SeatTaken", 0x8b2210, first_0x8b2210, (&seat_taken), &g_repeats_zzzzg);
static const uint8_t first_0x719fd0[] = {0x6a, 0xff, 0x68, 0x7c, 0xbc, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::ThemeAdded", 0x719fd0, first_0x719fd0, (&theme_added), &g_repeats_zzzzg);
static const uint8_t first_0x4bdb80[] = {0x6a, 0xff, 0x68, 0x9e, 0x29, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZG::FinancesRow", 0x4bdb80, first_0x4bdb80, (&finances_row), &g_repeats_zzzzg);
static const uint8_t first_0xcd7bb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x78, 0x6d, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZZG::ViewMade", 0xcd7bb0, first_0xcd7bb0, (&view_made), &g_repeats_zzzzg);
