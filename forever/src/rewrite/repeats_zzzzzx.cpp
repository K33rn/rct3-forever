// Many kinds again: things ended with all they hold, copies of names cut short, looks numbered, squares looked at, a key's place among names, what may be drawn, fences and signs begun.
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "sound_begun.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzx;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void linked_after(Node *head, Node *node) {
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}
void freed_at(void *self, uint32_t at_offset) {   // (when there is one)
    void *&room = in<void *>(self, at_offset);
    if (!room) return;
    freed(room);
    room = nullptr;
}
template <uint32_t N> void all_deleted(void *self, const uint16_t (&all)[N]) {
    for (const uint32_t one : all) deleted(in<void *>(self, one));
}
void ended(uint32_t ender, void *thing) {   // (when there is one)
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
void *array_of(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {   // (how many is kept before them)
    uint32_t *const room = (uint32_t *)room_for_many(many * size + 4);
    if (!room) return nullptr;
    *room = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, size, many, maker, ender);
    return room + 1;
}
void array_ended(void *all, uint32_t size, uint32_t ender) {
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, ender);
    freed(room);
}
Block held(Block text) {   // (by one more)
    text->holders++;
    return text;
}
uint8_t *all_fences() {   // (made when first asked for)
    enum : uint32_t { ITS = 0x130625c };
    if (!at(ITS)) {
        at<void *>(ITS) = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
        made_known(at<void *>(ITS));
    }
    return at<uint8_t *>(ITS);
}

// ---- 0x8541a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall drawn_ended(uint8_t *self) {   // each kind of it let go of by its keeper
    g_repeats_zzzzzx++;
    static const struct { uint32_t place, keeper; } ALL[] = {{0x118, 0x851450}, {0xf8, 0x851240}, {0xd8, 0x851030}, {0xb8, 0x850e20}, {0x98, 0x850c10}, {0x78, 0x850a00}, {0x60, 0x8507f0}, {0x40, 0x8505e0}, {0x28, 0x8503d0}};
    for (const auto &one : ALL) {
        const int32_t number = in<int32_t>(self, one.place);
        if (number >= 0) tell(one.keeper, in<void *>(self, one.place - 0xc), number, in(self, one.place - 4));
    }
}

// ---- 0x805fd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall kind_read_begun(uint8_t *self, uint8_t *maker, uint32_t name, uint32_t how) {   // known by its name from here on
    g_repeats_zzzzzx++;
    enum : uint32_t { NAMED = 8, FIELDS = 0x1c, NAME = 0x34, HOW = 0x38, MAKER = 0x130ac04, KIND = 0x130ac0c, ALL = 0x130ac08, MANY = 0x80 };
    tell(0xbec8b0, self, maker ? maker : at<uint8_t *>(MAKER));
    of(0x808700, self + FIELDS);
    in(self, HOW) = how;
    in(self, 0) = 0xf75414;
    in(self, NAME) = name;
    uint32_t kind[5];
    tell(0xbec4b0, kind, name, 0u);
    tell(0xbec600, self + NAMED, kind);
    tell(0xbec5e0, kind);
    ::made_known(maker, MAKER, KIND, 0);
    if (!at<void *>(ALL)) at<void *>(ALL) = made_new(0x18, 0x805df0, 0u, (uint32_t)MANY);
    uint8_t *const its = self;
    tell(0x805ec0, at<void *>(ALL), self + NAME, &its);
    return self;
}

// ---- 0xafdd70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall water_ended(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { SHOWN = 0x13ce65c, KEPT = 0x1094, KEPT_KNOWN = 0x13ce668 };
    static const uint16_t ROOMS[] = {0x1088, 0x107c, 0x64, 0x38, 0x20, 0x14, 8};
    in(self, 0) = 0xf969bc;
    ended(0xaf7ad0, at<void *>(SHOWN));
    at(SHOWN) = 0;
    of(0xafa490, self);
    ended(0xbe69d0, in<void *>(self, KEPT));
    at(KEPT_KNOWN) = 0;
    for (const uint32_t one : ROOMS) freed_at(self, one);
    of(0x8fb110, self);
}

// ---- 0x5d04a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_numbered(uint8_t *self, uint32_t *to) {   // all that is asked for of it, as the numbers its choices go by
    g_repeats_zzzzzx++;
    enum To : uint32_t { DIRECTION, SLOPE, BANK, FIRST, SECOND, THIRD, FOURTH, SPECIAL, HAS_OPPOSITE, SPEED };
    enum : uint32_t { DESIGN = 8, IS_FORWARD = 0x20, FORWARD = 0x50, BACK = 0x90, TURN = 0xd0, AS_IT_IS = 0x10edca8, LOOKS = 0x1c, FLAGS = 0x18, HAS_MORE = 0x400000, VERSION = 0xe4, OPPOSITE = 0x170, AT_START = 0x114, AT_END = 0x118 };
    const auto has = [](void *design, int32_t version) { return (in(design, FLAGS) & HAS_MORE) && in<int32_t>(design, VERSION) >= version; };
    void *const design = in<void *>(self, DESIGN), *const looks = in<void *>(design, LOOKS);
    to[FIRST] = of(0x5d1590, looks);
    to[SECOND] = of(0x5d15a0, looks);
    to[THIRD] = of(0x5d15b0, looks);
    to[FOURTH] = of(0x5d15c0, looks);
    to[HAS_OPPOSITE] = ((uint32_t(__fastcall *)(uint8_t))0x5d15f0)(has(design, 3) && in(design, OPPOSITE));
    uint8_t *const state = self + (self[IS_FORWARD] ? FORWARD : BACK);
    void *turn = in<void *>(self, TURN);
    void *slope = of<void *>(0xbc54b0, state), *bank = of<void *>(0xbc54e0, state);
    void *const its = in<void *>(state, 0);
    void *const special = has(its, 2) ? in<void *>(its, state[4] & 1 ? AT_START : AT_END) : nullptr;
    void *const speed = of<void *>(0xbc6ec0, state);
    if (!at(AS_IT_IS) && !self[IS_FORWARD]) {   // (each the other way round)
        turn = of<void *>(0xbc41b0, turn);
        slope = of<void *>(0xbc4b50, slope);
        bank = of<void *>(0xbc4c00, bank);
    }
    to[DIRECTION] = of(0x5d1470, turn);
    to[SLOPE] = of(0x5d14d0, slope);
    to[BANK] = of(0x5d1530, bank);
    to[SPECIAL] = of(0x5d15d0, special);
    to[SPEED] = of(0x5d1600, speed);
}

// ---- 0x47d570 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall sound_faded_in_there(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {   // (from nothing)
    g_repeats_zzzzzx++;
    enum : uint32_t { HEARS = 4, ITS = 0xc, FULL = 0x10, NAMED = 0x10ec9e8, LONG = 0x1c, IS_ENDING = 0x24, MAKER = 0x12f017c, KIND = 0x1400128 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + HEARS, at(NAMED));
    in(self, 0) = 0xf2dc90, in(self, HEARS) = 0xf2dc88;
    in<void *>(self, ITS) = made_new(SOUND_SIZE, 0x47d160, 0u, a, b, c, d, e);
    in<float>(self, FULL) = 1;
    in(self, 0x14) = in(self, 0x18) = in(self, 0x20) = in(self, 0x28) = 0;
    in<float>(self, LONG) = 10;
    self[IS_ENDING] = 0;
    ::made_known(maker, MAKER, KIND, HEARS);
    if (uint8_t *const sound = in<uint8_t *>(self, ITS)) {
        sound_loud(sound, 0);
        sound_begun(in<uint8_t *>(self, ITS));
    }
    return self;
}

// ---- 0xa59280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_window_ended(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { NAME = 0x174, ROWS = 0x180, ROWS_MANY = 0x184 };
    struct Row { void *shown, *beside; uint32_t unknown[15]; };
    static_assert(sizeof(Row) == 0x44);
    static const uint32_t TABLES[][2] = {{0, 0xf8f098}, {4, 0xf8f080}, {0xd4, 0xf8f054}, {0xf4, 0xf8f04c}};
    static const uint16_t WINDOWS[] = {0x178, 0x17c};
    tables_set(self, TABLES);
    all_deleted(self, WINDOWS);
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) {
        deleted(in<Row *>(self, ROWS)[i].shown);
        deleted(in<Row *>(self, ROWS)[i].beside);
    }
    if (void *const rows = in<void *>(self, ROWS)) {
        array_ended(rows, sizeof(Row), 0xa58e00);
        in(self, ROWS) = 0;
    }
    in(self, ROWS_MANY) = 0;
    let_go(in<Block>(self, NAME));
    of(0xa47070, self);
}

// ---- 0x607d00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl options_kept() {   // or it is said that they cannot be
    g_repeats_zzzzzx++;
    enum : uint32_t { OPTIONS = 0x1103c58 };
    if (!at(OPTIONS) || called<uint8_t>(0x47b570)) return;
    void *const box = new_box(0);
    const Block start = wide_text(""), title = wide_text("");
    const GameTextRef found("CantSaveOptionsTxt");
    box_asks(box, words_of(found), title, nullptr, ONE_BUTTON, start);
}

// ---- 0x994ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall land_is_free(uint8_t *self) {   // under all of its scenery; the squares that are not are kept
    g_repeats_zzzzzx++;
    enum : uint32_t { SQUARES = 0x54, THINGS = 0x190, THINGS_MANY = 0x194, SEEN = 0x120, IS_ALL_FREE = 0x1ec, IS_FREE = 0x1ed, NOT_FREE = 0x1f8, GRID = 0x9c };
    struct Tile { uint32_t flags, unknown[4]; };
    struct Grid { uint32_t unknown[4]; int32_t wide, high; const Tile *all; };
    struct Square { uint8_t unknown[0x12]; uint8_t marks; uint8_t unknown13[5]; };
    struct Squares { uint32_t unknown; uint8_t wide, high; uint8_t unknown6[0x1e]; const Square *all; };
    enum : uint32_t { IS_THERE = 1, IS_OWNED = 2 };
    void *const land = called<void *>(0x40a090);
    made_known(land);
    const Squares &squares = *in<const Squares *>(land, SQUARES);
    self[IS_ALL_FREE] = 1;
    in(self, NOT_FREE) = 0;
    for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++) {
        uint8_t *const thing = in<uint8_t **>(self, THINGS)[i];
        if (!thing) continue;
        const auto grid = [thing]() -> const Grid & { return *in<const Grid *>(thing, GRID); };
        for (int32_t z = 0; z < grid().high; z++)
            for (int32_t x = 0; x < grid().wide; x++) {
                if (!(grid().all[grid().wide * z + x].flags & IS_THERE)) continue;
                int32_t across, along;
                tell(0x828560, thing + GRID, x, z, &across, &along);
                self[IS_FREE] = 1;
                tell(0x48c620, called<void *>(0x44cc40), across, along, self + SEEN);
                if (!(squares.all[squares.wide * (uint8_t)along + (uint8_t)across].marks & IS_OWNED)) self[IS_FREE] = 0;
                if (self[IS_FREE]) continue;
                tell(0x994ac0, self, across, along);
                self[IS_ALL_FREE] = 0;
            }
    }
    return self[IS_ALL_FREE];
}

// ---- 0x67a410 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall button_looks(uint8_t *self) {   // as it is now: whether it may be pressed, and whether it is
    g_repeats_zzzzzx++;
    enum : uint32_t { FLAGS = 0x94, HOW = 0xe4, TEXT = 0xf4, SHOWN = 0xf8, IS_USABLE = 0xfc, USABLE_SET = 0x100, WAS_USABLE = 1 << 25, IS_PRESSED = 1 << 22, WAS_PRESSED = 1 << 23, IS_LIT = 1 << 5, IS_OVER = 1 << 9 };
    enum : uint32_t { USABLE_PLAIN = 0x10c, USABLE_LIT = 0x110, GREY_PLAIN = 0x104, GREY_LIT = 0x108, PRESSED_LOOK = 0x118, FADES = 0x200, FADES_OVER = 0x100, CLEAR = 0xec, CLEAR_USUAL = 0xf0 };
    const auto flags = [self]() -> uint32_t & { return in(self, FLAGS); };
    const auto is_usable = [self] { return ask<uint8_t>(self, IS_USABLE); };
    const auto text_looks = [self](uint32_t look) {
        if (void *const text = in<void *>(self, TEXT)) tell(0x6b01e0, text, in(self, look), 0u);
    };
    const bool was_usable = flags() & WAS_USABLE;
    if (is_usable() != was_usable || !(flags() & WAS_PRESSED) != !(flags() & IS_PRESSED)) {
        if (is_usable()) {
            flags() |= WAS_USABLE;
            text_looks(flags() & IS_LIT ? USABLE_LIT : USABLE_PLAIN);
            if (in(self, HOW) & FADES) {
                uint8_t *const shown = in<uint8_t *>(self, SHOWN);
                in(shown, CLEAR) = in(shown, CLEAR_USUAL);
            }
        } else {
            flags() &= ~WAS_USABLE;
            text_looks(flags() & IS_LIT ? GREY_LIT : GREY_PLAIN);
            if ((in(self, HOW) & FADES) && !((in(self, HOW) & FADES_OVER) && (flags() & IS_OVER))) in<float>(in<void *>(self, SHOWN), CLEAR) = 1;
        }
        ask(self, USABLE_SET, ask(self, IS_USABLE));
    }
    const uint32_t now = flags();
    const bool is_pressed = now & IS_PRESSED;
    if (is_pressed == !!(now & WAS_PRESSED)) return;
    flags() = is_pressed ? now | WAS_PRESSED : now & ~WAS_PRESSED;
    if (is_pressed) text_looks(PRESSED_LOOK);
}

// ---- 0x711ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall options_window_ended(uint8_t *self) {   // what was chosen is kept
    g_repeats_zzzzzx++;
    enum : uint32_t { HEARS = 4, SECOND = 0xc, WINDOW = 0x1c, LIST = 0x28, FIRST = 0x78, CHOICE = 0x13c, OVER = 0x9c, ONLY = 0x1306344, CLOSED = 0xfc, CHOSEN = 0x10, WHICH = 0x3f };
    static const uint32_t TABLES[][2] = {{0, 0xf69be8}, {HEARS, 0xf69be4}, {SECOND, 0xf69be0}};
    static const uint8_t WINDOWS[] = {FIRST, 0x94, 0x84, 0x80, 0x7c, 0x90, 0x8c, 0x88, WINDOW};
    tables_set(self, TABLES);
    *at<uint32_t *>(ONLY) = 0;
    ask(in<void *>(self, WINDOW), CLOSED);
    const uint8_t chosen = ask<uint8_t>(in<void *>(in<void *>(self, FIRST), CHOICE), CHOSEN);
    ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(WHICH, chosen);
    called(0x607d00);
    for (const uint32_t one : WINDOWS) {
        deleted(in<void *>(self, one));
        in(self, one) = 0;
    }
    in(in<void *>(self, OVER), WINDOW) = 0;
    of(0x6a1e20, in<void *>(self, OVER));
    of(0x63ab90, self + LIST);
    of(0x440ed0, self + SECOND);
    of(0x63d010, self + HEARS);
    in(self, 0) = 0xf2694c;
}

// ---- 0x97e0a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tab_chosen(uint8_t *self, uint8_t *tab, uint32_t how) {   // the group that it is of opened, all others closed
    g_repeats_zzzzzx++;
    enum How : uint32_t { ALONE, OPENED, CLOSED, FOLDED };
    enum : uint32_t { CHOSEN = 0xd8, GROUP = 0xf0, SHOWN = 0x104, IS_OPEN = 0x108, IS_NEW = 0x109, OPEN_LOOK = 0x10f0c9c, CLOSED_LOOK = 0x10f0c94, NEW_LOOK = 0x10f0c8c };
    static const uint16_t GROUPS[] = {0xe0, 0xf4, 0x108};
    uint8_t *before = in<uint8_t *>(self, CHOSEN);
    in<uint8_t *>(self, CHOSEN) = tab;
    void *const group = tab ? in<void *>(tab, GROUP) : nullptr;
    if (before) {
        of(0x6b0990, in<void *>(before, SHOWN));
        if (in<void *>(before, GROUP) != group) before = nullptr;
    }
    if (tab) of(0x6afc20, in<void *>(tab, SHOWN));
    if (!before && how == FOLDED) how = OPENED;
    if (tab && group) switch (how) {
        case ALONE:
            tell(0x97cd00, group, 0u);
            [[fallthrough]];
        case OPENED:
            tab[IS_OPEN] = 1;
            tell(0x6ad0b0, tab, at(OPEN_LOOK));
            break;
        case CLOSED: {
            const bool is_new = tab[IS_NEW] == 0;
            tab[IS_OPEN] = 0;
            tell(0x6ad0b0, tab, at(is_new ? NEW_LOOK : CLOSED_LOOK));
            break;
        }
        case FOLDED: tell(0x97cd70, group, before, tab, (uint32_t)!tab[IS_OPEN]); break;
        }
    for (const uint32_t one : GROUPS) {
        void *const its = in<void *>(self, one);
        if (its != group) tell(0x97cd00, its, 0u);
    }
    of(0x97dc80, self);
    of(0x97c630, self);
}

// ---- names that end in what tells them from others --------------------------------------------------------------------------------------------------------------------------
void name_cut(Block &name) {   // when there is no such file, without its last letters
    static const uint8_t LAST[] = {'D', 'e', 'm', 'o'};
    enum : uint32_t { MANY = sizeof LAST };
    const auto has_them = [&name] {
        const Bytes bytes(name);
        if (of<uint8_t>(0xbdac20, &bytes.block)) return false;
        const uint32_t length = name->length;
        if (length < MANY) return false;
        for (uint32_t i = 0; i < MANY; i++)
            if (((int32_t(__cdecl *)(uint32_t))0xdde005)(name->wide[name->length - MANY + i]) != LAST[i]) return false;
        return true;
    };
    if (has_them()) tell(0xbd0080, &name, name->length - MANY);
}

// ---- 0x4a3ed0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_name_cut(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { NAME = 0xb4, IS_CUT = 0x1c0 };
    name_cut(in<Block>(self, NAME));
    self[IS_CUT] = 1;
}

// ---- 0xb931d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall path_name_cut(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { NAME = 0x44, IS_CUT = 0x6c };
    name_cut(in<Block>(self, NAME));
    self[IS_CUT] = 1;
}

// ---- 0xbfab20 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall buffer_begun(uint8_t *self, uint8_t *keeper, const uint32_t *design, uint8_t is_now) {   // among those of its kind
    g_repeats_zzzzzx++;
    enum : uint32_t { DESIGN = 8, KIND = 0x14, LINK = 0x1c, ITS = 0x2c, KEEPER = 0x30, IS_FIRST = 0x34, KEPT = 0x464, SECOND = 0x470, USUAL_LIST = 0x2c, OTHER_LIST = 0x14, READY = 0x10 };
    enum Kind : uint32_t { PLAIN = 0, READ = 1, WRITTEN = 4, KEPT_ONE = 8 };
    in(self, 0) = 0xfa5a08;
    in(self, 4) = 1;
    memcpy(self + DESIGN, design, 0x14);
    Node *const link = (Node *)(self + LINK);
    link->value = self;
    in(self, 0x28) = in(self, ITS) = 0;
    in<uint8_t *>(self, KEEPER) = keeper;
    self[IS_FIRST] = 1;
    in(self, 0x38) = in(self, 0x4c) = in(self, 0x50) = 0;
    const uint32_t kinds = in(self, KIND);
    const uint32_t kind = kinds & KEPT_ONE ? KEPT_ONE : kinds & WRITTEN ? WRITTEN : kinds & READ ? READ : PLAIN;
    in(self, KIND) = kind;
    linked_after(in<Node *>(in<void *>(keeper, KEPT), kind == WRITTEN || kind == READ ? OTHER_LIST : USUAL_LIST), link);
    if (is_now) {
        uint32_t held[5];
        of(0xc31000, held);
        held[0] = 0xfa59e8;
        of(0xc30b60, held);
        ask(self, READY);
        in(self, ITS) = tell(0xc5c7f0, in<void *>(in<void *>(self, KEEPER), SECOND), self + DESIGN);
        tell(0xbf9f70, self, held);
        of(0xc30b70, held);
        of(0xc31280, held);
    }
    return self;
}

// ---- 0x5cf820 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall seats_passed(uint8_t *self, int32_t many) {   // told when one of its cars has a seat in reach
    g_repeats_zzzzzx++;
    enum : uint32_t { CARS = 0x28, ANY = 0x68, TRACK = 0x130b5c8, PIECE = 0x12f5608, PIECE_OF = 0xbc, FROM = 0x1c0, SEATS_MANY = 0xe8 };
    for (int32_t i = 0; i < many; i++) {
        void *const car = in<void *>(self, CARS + i * 4);
        if (!car) continue;
        uint8_t *const its = part_in(car, TRACK);
        if (!its) continue;
        uint8_t *const piece = part_of(&in(its, PIECE_OF), PIECE);
        if (!piece) continue;
        const float from = in<float>(piece, FROM);
        const float to = kept(of<Exact>(0x5bd740, piece) + from);
        void *const ride = of<void *>(0x5bffe0, piece);
        const int32_t seats = in<int32_t>(ride, SEATS_MANY);
        for (int32_t k = 0; k < seats; k++) {
            void *const seat = tell<void *>(0x5d4df0, ride, k);
            const float first = ((float(__fastcall *)(void *))0x55f590)(seat), second = ((float(__fastcall *)(void *))0x5657b0)(seat);
            if (tell<uint8_t>(0x5dbc60, ride, from, to, second, first)) self[ANY] = 1;
        }
    }
}

// ---- 0x5aa650 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall seat_chosen(uint8_t *self, uint8_t *car) {   // the one as far on as those before it have, when it is free
    g_repeats_zzzzzx++;
    enum : uint32_t { SEATS = 0x3d0, SEATS_MANY = 0x3d4, CARS = 0x6ac, CAR = 0x12f537c, ITS_MANY = 0x7b4, NUMBER = 0x120, REFERENCE_SIZE = 0x1c };
    struct Seat { int32_t train; uint32_t unknown4; uint32_t taken; uint32_t unknownC[7]; };
    static_assert(sizeof(Seat) == 0x28);
    if (in<int32_t>(car, ITS_MANY) <= 0) return -1;
    void *const train = of<void *>(0x510d30, car);
    int32_t before = 0;
    const int32_t trains = in<int32_t>(train, NUMBER);
    for (int32_t i = 0; i < trains; i++) before += of<int32_t>(0x5636a0, other<CAR>(in<uint8_t *>(self, CARS), i * REFERENCE_SIZE));
    int32_t i = 0;
    for (uint8_t *one = tell<uint8_t *>(0x561240, train, i); one != car; one = tell<uint8_t *>(0x561240, train, i)) {
        before += in<int32_t>(one, ITS_MANY);
        i++;
    }
    const int32_t many = in<int32_t>(self, SEATS_MANY), number = in<int32_t>(train, NUMBER);
    const Seat *const seats = in<const Seat *>(self, SEATS);
    if (before < many && seats[before].train == number && !seats[before].taken) return before;
    // The game looks for another here, but only ever at what is kept before the first of them.
    return many > 0 && seats[-1].train == number && !seats[-1].taken ? 0 : -1;
}

// ---- 0xaf2330 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__stdcall soaked_bar(uint32_t of_what, uint32_t how) {
    g_repeats_zzzzzx++;
    void *const room = memory(0xd0);
    if (!room) return nullptr;
    const Text name(wide_text("SpecialSoakedIdentbar")), none(wide_text(""));
    return tell<void *>(0xaf19c0, room, 0u, of_what, how, &none.block, 1.0f, 0u, &name.block);
}

// ---- 0xa44b00 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall choice_heard(uint8_t *self, int32_t what, uint32_t) {   // a row, or one of the buttons before them
    g_repeats_zzzzzx++;
    enum Button : uint32_t { THIRD, FIFTH, NEXT, SECOND, FOURTH, BACK, DONE };
    enum : int32_t { ROWS = 32345244, BUTTONS = ROWS - 7 };
    enum : uint32_t { WINDOW = 0x194, BOX = 0x198, FIRST = 0x238, LAST = 0x23c, ALL = 0x240, MANY = 0x244, CHOSEN = 0x248, WAS_CHOSEN = 0x24c, IS_KEPT = 0x250 };
    if (what >= ROWS && what < ROWS + in<int32_t>(self, MANY) && what - ROWS != in<int32_t>(self, CHOSEN)) {
        const auto shown = [self](uint32_t is_shown) { tell(0xa40450, self, in<const uint32_t *>(self, ALL)[in<int32_t>(self, CHOSEN)], is_shown); };
        shown(0);
        in<int32_t>(self, CHOSEN) = what - ROWS;
        of(0xa432a0, self);
        shown(1);
        return 1;
    }
    switch ((uint32_t)(what - BUTTONS)) {
    case SECOND: tell(0xa44570, self, 2u); return 1;
    case THIRD: tell(0xa44570, self, 3u); return 1;
    case FOURTH: tell(0xa44570, self, 4u); return 1;
    case FIFTH: tell(0xa44570, self, 5u); return 1;
    case NEXT: {
        of(0x6b0990, in<void *>(self, FIRST));
        of(0x6b0990, in<void *>(self, LAST));
        of(0x6a65b0, self + BOX);
        const uint32_t window = in(self, WINDOW);
        in(self, CHOSEN) = in(self, WAS_CHOSEN);
        tell(0x440bf0, called<void *>(0x440fd0), window, 0u);
        return 1;
    }
    case DONE:
        tell(0xa41870, self, 2u);
        if (self[IS_KEPT]) tell(0xa44570, self, 1u);
        return 1;
    case BACK: tell(0xa41870, self, 1u); return 1;
    }
    return 0;
}

// ---- 0xadb1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall burst_kind_ended(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { HEARS = 0x40, OF_WHAT = 0x48, SECOND = 0xc0, LINK = 0xdc, IS_TOLD = 0xe8, THIRD = 0xfc, KIND = 0x13ce508, OBJECT = 0xc, TOLD = 0x1c };
    static const uint32_t TABLES[][2] = {{0, 0xf95478}, {4, 0xf95474}, {HEARS, 0xf9546c}};
    static const uint8_t HELD[] = {0xf0, 0xf4, 0xf8};
    tables_set(self, TABLES);
    if (void *const object = in<void *>(in<void *>(self, OF_WHAT + 4), OBJECT))
        if (self[IS_TOLD]) ask(part_in(object, KIND), TOLD);
    unlink((Node *)(self + LINK));
    for (const uint32_t one : HELD)
        if (void *const its = in<void *>(self, one)) ask(its, 4, 1u);
    reference_gone(self, THIRD);
    reference_gone(self, SECOND);
    reference_gone(self, OF_WHAT);
    of(0xcd2b50, self + HEARS);
    of(0x800940, self);
}

// ---- 0xb5a840 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_followed(uint8_t *self, void *animal, uint32_t how, uint8_t is_plain) {
    g_repeats_zzzzzx++;
    enum : uint32_t { SHOWN = 0x130, WHAT = 0x140, HANDLE = 0x144, IS_OPEN = 0x156, ITS = 0x158, IS_NEW = 0x15c, HOW = 0x160, OBJECT = 0xc, OPENED = 0xf8, CLOSED = 0xfc, SIZE = 0x120, NAMED = 0x48 };
    const bool has_one = in(in<void *>(self, HANDLE), OBJECT) != 0, is_open = self[IS_OPEN] != 0;
    if (has_one && is_open) ask(self, CLOSED);
    if (has_one || !is_open) ask(self, OPENED);
    in(self, HOW) = how;
    forget(self + WHAT);
    refer(self + WHAT, of<uint8_t *>(0x805700, animal));
    self[IS_NEW] = 1;
    tell(0xb567f0, animal, self + SHOWN, 0u);
    void *its = nullptr;
    if (!is_plain)
        if (void *const room = memory(SIZE)) its = tell<void *>(0x6c3050, room, 0u, 0u, ask((uint8_t *)animal + NAMED, 0));
    in<void *>(self, ITS) = its;
}

// ---- 0x5bd9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall turns_begun(uint8_t *self, const uint8_t *design) {   // how it is turned, one after the other, as its design may be
    g_repeats_zzzzzx++;
    enum : uint32_t { KIND = 0x10, FLAGS = 0x18, IS_TURNED = 2, WAY = 0x2b0, TURNS = 0x2b4, MANY = 3, SIZE = 0x40 };
    if (!design) return;
    if (in((void *)design, FLAGS) & IS_TURNED) in(self, WAY) = 1;
    else {
        const uint32_t kind = in((void *)design, KIND);
        if (kind == 0x29 || (kind >= 0x4d && kind <= 0x4f)) in(self, WAY) = 2;
    }
    if (!in(self, WAY)) return;
    void *const room = room_for_many(MANY * SIZE);
    if (room) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(room, SIZE, MANY, 0x4077c0);
    in<void *>(self, TURNS) = room;
    for (uint32_t i = 0; i < MANY; i++) {
        float *const turn = in<float *>(self, TURNS) + i * 16;
        for (uint32_t k = 0; k < 16; k++) turn[k] = k % 5 ? 0.0f : 1.0f;   // (no turn at all)
    }
}

// ---- 0x71e570 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall fence_made(uint8_t *self, uint8_t x, uint8_t z, uint8_t *design, uint32_t height, uint8_t side, uint32_t how, uint8_t a, uint8_t b, uint8_t c) {
    g_repeats_zzzzzx++;
    enum : uint32_t { HEIGHT = 0x60, DESIGN = 0x74, X = 0x88, Z = 0x89, THIRD = 0x8c, SIDE = 0x8d, HOW = 0xa4, IS_LOW = 0xbc, FIRST = 0xd0, SECOND = 0xd1 };
    made_known(self);
    uint8_t *const made = (uint8_t *)made_new(0x130, 0x72d930, 0u, 0u, 0u);
    made[X] = x, made[Z] = z;
    refers_as(made + DESIGN, design);
    made[FIRST] = a, made[SECOND] = b;
    made[SIDE] = side;
    in(made, HOW) = how;
    made[THIRD] = c;
    made[HEIGHT] = (uint8_t)height;
    if (((uint8_t(__fastcall *)(uint8_t, uint8_t, uint32_t, uint32_t))0x71c670)(x, z, height, how)) made[IS_LOW] = 1;
    made_known(made);
    return made;
}

// ---- 0xad16a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall paint_window_ended(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { HEARS = 0xd4, KEEPER = 0x124, NAME = 0x134, ITS = 0x10, CLOSED = 0xe4 };
    static const uint32_t TABLES[][2] = {{0, 0xf94d98}, {4, 0xf94d84}, {HEARS, 0xf94d7c}};
    static const uint16_t WINDOWS[] = {0x10c, 0x104, 0x108, 0xd8, 0xdc, 0xe0, 0xe4, 0x120, 0x130};
    tables_set(self, TABLES);
    all_deleted(self, WINDOWS);
    of(0xad12e0, self);
    const auto its = [self] { return ask<void *>(in<void *>(self, KEEPER), ITS); };
    if (its()) ask(its(), CLOSED);
    let_go(in<Block>(self, NAME));
    in(self, HEARS) = 0xf941ec;
    of(0x6b0ea0, self);
}

// ---- 0x826920 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_placed(uint8_t *self) {   // on the first of its track's pieces that is there
    g_repeats_zzzzzx++;
    enum : uint32_t { TRACK = 0x18, PIECES_MANY = 0x13c, PIECE = 0x130b588 };
    uint8_t *const track = part_of(&in(self, TRACK), ATTRACTION);
    if (!track) return;
    for (int32_t i = 0; i < in<int32_t>(track, PIECES_MANY); i++) {
        uint32_t reference[5];
        uint8_t *const found = tell<uint8_t *>(0x664810, track, reference, i);
        uint8_t *const piece = part_of(found + 4, PIECE);
        reference_ended(reference);
        if (!piece) continue;
        tell(0x8268a0, piece, self);
        return;
    }
}

// ---- 0xc03e00 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_be_drawn_on(uint8_t *self, uint32_t which) {   // whether that card can draw on all kinds of pictures the game has
    g_repeats_zzzzzx++;
    enum : uint32_t { CARDS = 4, IS_SLOW = 0x13d3170, ASKED = 0x28, NOT_THAT = 0x8876086a, IS_WRONG = 0x8876086c };
    enum Picture : uint32_t { FULL = 21, FULL_PLAIN, SMALL, SMALL_FIFTEEN, PACKED_ONE = 0x31545844, PACKED_THREE = 0x33545844 };
    static const uint32_t DEPTHS[][2] = {{SMALL, SMALL_FIFTEEN}, {SMALL, SMALL}, {FULL_PLAIN, FULL_PLAIN}, {FULL_PLAIN, FULL}};
    static const uint32_t SCREENS[] = {SMALL, SMALL_FIFTEEN, FULL_PLAIN}, PICTURES[] = {FULL, SMALL, PACKED_ONE, PACKED_THREE};
    const uint32_t kind = at<uint8_t>(IS_SLOW) ? 2 : 1;
    const auto asked = [=](uint32_t screen, uint32_t use, uint32_t of_what, uint32_t picture) { return com(in<void *>(self, CARDS), ASKED, which, kind, screen, use, of_what, picture); };
    bool is_any = false;
    for (const uint32_t(&one)[2] : DEPTHS) {
        const uint32_t result = asked(one[0], 1, 1, one[1]);
        if (result == IS_WRONG) return 0;
        if (!result) is_any = true;
    }
    if (!is_any) return 0;
    is_any = false;
    for (const uint32_t screen : SCREENS) {
        bool is_all = true;
        for (const uint32_t picture : PICTURES) {
            const uint32_t result = asked(screen, 0, 3, picture);
            if (result == IS_WRONG) return 0;
            if (result == NOT_THAT) is_all = false;
        }
        if (is_all) is_any = true;
    }
    return is_any;
}

// ---- 0x98ab20 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall research_as(uint8_t *self, uint8_t *from) {
    g_repeats_zzzzzx++;
    enum : uint32_t { NUMBER = 0x14, NAME = 0x18, SECOND = 0x1c, REST = 0x30, FLAG = 0x40, LAST = 0x44 };
    refers_as(self, from);
    in(self, NUMBER) = in(from, NUMBER);
    text_shared(in<Block>(self, NAME), in<Block>(from, NAME));
    refers_as(self + SECOND, from + SECOND);
    memcpy(self + REST, from + REST, FLAG - REST);
    self[FLAG] = from[FLAG];
    memcpy(self + LAST, from + LAST, 0x14);
    return self;
}

// ---- 0x733d90 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall fence_shown(uint8_t *self, uint8_t *maker, uint32_t x, uint32_t z, uint8_t *of_what, uint8_t how) {   // kept with its square
    g_repeats_zzzzzx++;
    enum : uint32_t { ITS = 4, HOW = 8, X = 0xc, Z = 0x10, NUMBER = 0x14, WHAT = 0x18, OBJECT = 0xc, MAKER = 0x1306400, SQUARES = 0x54, SQUARE_FENCE = 0xc };
    self[HOW] = how;
    in(self, X) = x, in(self, Z) = z;
    in(self, 0) = 0xf6a99c;
    in(self, ITS) = 0;
    in<int32_t>(self, NUMBER) = -1;
    uint8_t *const what = self + WHAT, *const handle = in<uint8_t *>(of_what, 4);
    in(what, 0) = 0xf26ae0;
    in<uint8_t *>(what, 0x10) = what;
    in(handle, 8)++;
    in<uint8_t *>(what, 4) = handle;
    linked_after(in<Node *>(handle, 0x20), (Node *)(what + 8));
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    uint8_t *const fences = all_fences();
    if (in(in<void *>(what, 4), OBJECT)) tell(0x724050, fences, what);
    in<void *>(self, ITS) = made_new(0x40, 0x729850, 0u, self);
    in<uint8_t *>(tell<void *>(0x72f230, fences + SQUARES, in(self, X), in(self, Z)), SQUARE_FENCE) = self;
    return self;
}

// ---- 0x81b100 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ghost_choices(uint8_t *self, uint8_t *to) {   // two lines of a list: which it is, and how it looks
    g_repeats_zzzzzx++;
    enum : uint32_t { NAME = 0x7c, LOOK = 0x58, STATE = 0xc8, WRITTEN = 0x9c, WORDS = 0x12f9ba4, FIRST = 0x1301d60, SECOND = 0x12faaf4, WIDE = 0x3c, NAME_HEARD = 0x9165, LOOK_HEARD = 0x9145, POINTER = 0x12f8084, POINTER_OF = 0x28 };
    uint8_t *const name = (uint8_t *)made_new(0x164, 0x6a2620, 0u, 0u, self + NAME, (uint32_t)NAME_HEARD);
    tell(0xbd14e0, name + WRITTEN, (uint32_t)WORDS);
    tell(0x6649b0, to, name, (uint32_t)FIRST);
    const uint32_t wide = in(to, WIDE);
    if (!at<void *>(POINTER)) made_new(0x54, 0x659770, 0u);
    const float width = ((float(__thiscall *)(void *, uint32_t))0x63a860)(in<void *>(at<void *>(POINTER), POINTER_OF), wide);
    void *const look = made_new(0x1b4, 0x599990, 0u, 0u, self + LOOK, width, (uint32_t)LOOK_HEARD);
    tell(0x6649b0, to, look, (uint32_t)SECOND);
    const uint32_t state = in(self, STATE);
    if (state < 2) tell(0x598820, look, state ? 0u : 2u, 0u);
}

// ---- 0xb117e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall name_placed(const Block *name, const Block *all, int32_t many, int32_t *where, uint32_t) {   // whether it is among them, and where it is or would be
    g_repeats_zzzzzx++;
    int32_t low = 0, high = many - 1;
    while (low <= high) {
        const int32_t middle = (low + high) >> 1;
        int32_t order;
        {
            const Text other_one(held(all[middle])), one(held(*name));
            uint8_t by[4];
            order = tell<int32_t>(0xcd5150, by, &one.block, &other_one.block);
        }
        if (!order) {
            *where = middle;
            return 1;
        }
        if (order < 0) high = middle - 1;
        else low = middle + 1;
    }
    *where = low;
    return 0;
}

// ---- 0xab0380 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall path_goes_on(uint8_t *self, uint32_t side, int32_t height) {   // whether another may join it there
    g_repeats_zzzzzx++;
    enum Kind : uint32_t { LIFT = 2, SLOPE = 6, STEEP, LEFT, RIGHT, KINDS };
    enum : uint32_t { KIND = 0x120, TALL = 0x124, SIDE = 0x130, HEIGHT = 0x134, JOINED = 0x1c4, ITS_SIDE = 0x7c };
    const uint32_t kind = in(self, KIND);
    if (kind >= KINDS) return 0;
    const int32_t own = in<int32_t>(self, HEIGHT);
    if (kind == LIFT) return height == own || height == in<int32_t>(self, TALL) + own;
    if (kind < SLOPE) {
        for (const Node *node = in<const Node *>(self, JOINED); node && node->next; node = node->next) {
            void *const its = node->value;
            if (in(its, ITS_SIDE) != side) continue;
            if (tell<uint8_t>(0xa96ea0, its, height - in<int32_t>(self, HEIGHT))) return 0;
            if (tell<uint8_t>(0xa96ec0, node->value, height - in<int32_t>(self, HEIGHT))) return 1;
        }
        return height == in<int32_t>(self, HEIGHT);
    }
    if (height == own && side == in(self, SIDE)) return 1;   // (at its foot, then at its top)
    if (height != own + (kind == STEEP ? 2 : 1)) return 0;
    const uint32_t turned = kind == LEFT ? 1 : kind == RIGHT ? 3 : 2;
    return side == ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(in(self, SIDE), turned);
}

// ---- 0x77bf40 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall wish_seen_to(uint8_t *self) {   // the first of its wishes that can be; it is no longer one then
    g_repeats_zzzzzx++;
    enum : uint32_t { WISHES = 0xe0, LEAVES = 0x40 };
    static const struct { uint32_t wish, how, what; } ALL[] = {{0x10, 0x778880, 12}, {0x20, 0x778880, 13}, {4, 0x778880, 11}, {1, 0x7789c0, 1}, {2, 0x7789c0, 2}, {8, 0x7789c0, 0x40}, {0x200, 0x7789c0, 0x10000}, {0x80, 0x778b00, 0}, {0x100, 0x778c90, 0}};
    if (in(self, WISHES) & LEAVES) {
        tell(0x778580, self, 1u);
        return 1;
    }
    for (const auto &one : ALL) {
        if (!(in(self, WISHES) & one.wish)) continue;
        if (!(one.what ? tell<uint8_t>(one.how, self, one.what) : of<uint8_t>(one.how, self))) continue;
        in(self, WISHES) &= ~one.wish;
        return 1;
    }
    return 0;
}

// ---- 0xcc50e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall model_begun(uint8_t *self, uint32_t a, uint32_t b, uint32_t c) {   // with something of its own for each of its parts
    g_repeats_zzzzzx++;
    enum : uint32_t { DESIGN = 0x18, PARTS = 0x2c, ALL = 0x13fa010 };
    of(0xcc1dd0, self);
    tell(0xcc4f30, self + DESIGN, a, b, c);
    in(self, 0) = 0xfc31fc;
    tell(0xcc55e0, (void *)ALL, self + DESIGN, self);
    const uint32_t many = of(0xcc4820, in<void *>(self, DESIGN));
    in<void *>(self, PARTS) = room_for_many(many * 4);
    for (uint32_t i = 0; i < many; i++) {
        void *const room = memory(4);
        void *const part = room ? tell<void *>(0xcc5700, room, tell(0xcc4840, in<void *>(self, DESIGN), i), b, c) : nullptr;
        in<void **>(self, PARTS)[i] = part;
    }
    return self;
}

// ---- 0xc1b480 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pictures { uint32_t many; void **all; };
Pictures *__fastcall pictures_found(uint32_t from, uint32_t many, const char *const *names, uint32_t where) {   // each by its name
    g_repeats_zzzzzx++;
    enum : uint32_t { HOLDERS = 0x12 };
    const auto let_go_of = [](void *picture) {
        uint16_t &holders = in<uint16_t>(picture, HOLDERS);
        if (!--holders) ask(picture, 0, 1u);
    };
    Pictures *const pictures = (Pictures *)memory(sizeof(Pictures));
    if (pictures) {
        pictures->many = many;
        pictures->all = (void **)room_for_many(many * 4);
        memset(pictures->all, 0, many * 4);
    }
    if (!names || !where) return pictures;
    for (uint32_t i = 0; i < many; i++) {
        uint32_t reference[7];
        const uint32_t found = in(tell<void *>(0x403f30, reference, names[i], where, 1u), 8);
        void *const picture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xc1b390)(from, found, 0);
        of(0xbd1880, reference);
        if (void *const before = pictures->all[i]) let_go_of(before);
        pictures->all[i] = picture;
        if (pictures->all[i]) in<uint16_t>(pictures->all[i], HOLDERS)++;
        let_go_of(picture);
    }
    return pictures;
}

// ---- 0x6c4820 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall challenge_ended(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { NUMBER = 0x58, KEEPER = 0x1305e20, MANY = 8 };
    static const uint32_t TABLES[][2] = {{0, 0xf62430}, {4, 0xf6242c}, {0x40, 0xf62428}};
    static const uint8_t NAMES[] = {0x88, 0x84, 0x80, 0x7c, 0x54};
    tables_set(self, TABLES);
    if (in<int32_t>(self, NUMBER) >= 0) {
        for (uint32_t i = 0; i < MANY; i++) deleted(tell<void *>(0x6c8180, at<void *>(KEEPER), in(self, NUMBER), i));
        tell(0x6c8000, at<void *>(KEEPER), self);
    }
    for (const uint32_t one : NAMES) let_go(in<Block>(self, one));
    of(0x800940, self);
}

// ---- 0xa33ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall finances_window_ended(uint8_t *self) {
    g_repeats_zzzzzx++;
    enum : uint32_t { WINDOWS = 0xd8, WINDOWS_MANY = 6, FIRST = 0xf0, SECOND = 0xf4, ROWS = 0xf8, ROWS_MANY = 0xfc, SHOWN = 10 };
    struct Row { uint32_t unknown; void *shown[SHOWN]; };
    static_assert(sizeof(Row) == 0x2c);
    in(self, 0) = 0xf89878, in(self, 4) = 0xf89864;
    for (uint32_t i = 0; i < WINDOWS_MANY; i++) deleted(in<void *>(self, WINDOWS + i * 4));
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++)
        for (uint32_t k = 0; k < SHOWN; k++) deleted(in<Row *>(self, ROWS)[i].shown[k]);
    freed_at(self, ROWS);
    in(self, ROWS_MANY) = 0;
    deleted(in<void *>(self, FIRST));
    deleted(in<void *>(self, SECOND));
    freed_at(self, ROWS);
    of(0x6b0ea0, self);
}

// ---- 0x733f00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall fence_shown_ended(uint8_t *self) {   // its square is without it
    g_repeats_zzzzzx++;
    enum : uint32_t { ITS = 4, X = 0xc, Z = 0x10, WHAT = 0x18, OBJECT = 0xc, SQUARES = 0x54, SQUARE_FENCE = 0xc };
    struct Squares { uint8_t wide, high, unknown2[2]; uint8_t **all; };
    in(self, 0) = 0xf6a99c;
    Squares &squares = in<Squares>(all_fences(), SQUARES);
    const int32_t x = in<int32_t>(self, X), z = in<int32_t>(self, Z);
    if (x < squares.wide && z < squares.high)
        if (uint8_t *const square = squares.all[squares.wide * (uint8_t)z + (uint8_t)x]) {
            in(square, SQUARE_FENCE) = 0;
            tell(0x72f2b0, &squares, in(self, X), in(self, Z));
        }
    if (in(in<void *>(self, WHAT + 4), OBJECT)) tell(0x71d9d0, all_fences(), self + WHAT);
    deleted(in<void *>(self, ITS));
    in(self, ITS) = 0;
    reference_gone(self, WHAT);
    in(self, 0) = 0xf2694c;
}

// ---- 0x7bcdd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall particles_made(uint8_t *self) {   // those of the file that are not there yet, by the names it has
    g_repeats_zzzzzx++;
    enum : uint32_t { ALL = 0x14, NAMES = 0x28, MANY = 0x30, NAMES_AT = 0x38, OBJECT = 0xc, SIZE = 0x68, NAME = 0x40, FLAGS = 0x4c, LAST = 0x50 };
    struct Kind { uint32_t unknown; void *handle; uint32_t unknown8[5]; uint8_t flags[3], unknown1F; uint32_t last; };
    static_assert(sizeof(Kind) == 0x24 && offsetof(Kind, flags) == 0x1c);
    for (uint32_t i = 0; i < in(self, MANY); i++) {
        const Kind &kind = in<const Kind *>(self, ALL)[i];
        if (in(kind.handle, OBJECT)) continue;
        uint8_t *const made = (uint8_t *)made_new(SIZE, 0x7bc6e0, 0u, 0u, 0u);
        const char *const name = in<const char *>(self, NAMES) + in<const uint32_t *>(self, NAMES_AT)[i] + 2;   // (after how long it is)
        let_go(in<Block>(made, NAME));
        in<Block>(made, NAME) = name ? wide_text(name) : no_wide_text();
        memcpy(made + FLAGS, kind.flags, sizeof kind.flags);
        in(made, LAST) = kind.last;
        made_known(made);
    }
}

// ---- 0x9bc740 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall designer_named(uint8_t *self, Block *to) {   // with its whole name when it is wide enough
    g_repeats_zzzzzx++;
    enum : uint32_t { LEFT = 0x7c, RIGHT = 0x84, SHORT = 0x1302d60 };
    *to = (Exact)in<float>(self, RIGHT) - in<float>(self, LEFT) < 500 ? wide_text("Advanced Particle Designer") : wide_or_none(at<const uint16_t *>(SHORT));
    return to;
}

// ---- 0x5f21a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall held_there(uint8_t *self, uint8_t *thing) {   // what was held there let go of first
    g_repeats_zzzzzx++;
    enum : int32_t { LEFT = -2, RIGHT = -1 };
    enum : uint32_t { PLACES = 0x40, LEFT_PLACE = 0x48, RIGHT_PLACE = 0x64, WHERE = 0x11c, KIND = 0x12f565c, SIZE = 0x1c };
    const int32_t where = in<int32_t>(thing, WHERE);
    const auto place = [=] { return where == LEFT ? self + LEFT_PLACE : where == RIGHT ? self + RIGHT_PLACE : in<uint8_t *>(self, PLACES) + where * (int32_t)SIZE; };
    uint8_t *const before = other<KIND>(place(), 0);
    if (before) tell(0x5ed140, before, thing);
    tell(0x5ed090, thing, before);
    tell(0x5ed140, thing, 0u);
    kept_anew(place(), 0xf3fae0, thing, 0x5eb9b0);
}

// ---- 0x9ca180 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall emitter_added(uint8_t *self, void *emitter) {
    g_repeats_zzzzzx++;
    enum : uint32_t { REFERENCES = 0x54, REFERENCES_MANY = 0x58, ALL = 0xcc, MANY = 0xd0, SHOWN = 0x4c, HOW = 0xd8, FIRST_TIME = 0xa0, LAST_TIME = 0xa4, SIZE = 0x14 };
    tell(0x9c6490, self + ALL, in(self, MANY) + 1);
    in<void **>(self, ALL)[in<int32_t>(self, MANY) - 1] = emitter;
    tell(0x5501e0, self + REFERENCES, in(self, REFERENCES_MANY) + 1);
    uint32_t to_it[5];
    in_place::reference_to(to_it, emitter);
    refers_as(in<uint8_t *>(self, REFERENCES) + (in<int32_t>(self, REFERENCES_MANY) - 1) * (int32_t)SIZE, (uint8_t *)to_it);
    of(0x40f730, to_it);
    of(0x9cbb30, emitter);
    tell(0x9cbc50, emitter, in(self, HOW));
    tell(0x9cc9f0, emitter, in(self, SHOWN));
    in<float>(self, FIRST_TIME) = in<float>(self, LAST_TIME) = -1;
}

// ---- 0x58eb20 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall flags_sized(uint8_t *self, int32_t many) {   // as many rows of flags, the first of them as they were
    g_repeats_zzzzzx++;
    struct Flags { uint32_t unknown; uint32_t many, room; uint32_t *all; uint8_t is_on, unknown11[3]; };
    struct Rows { Flags *all; int32_t many; } &rows = *(Rows *)self;
    static_assert(sizeof(Flags) == 0x14);
    if (many == rows.many) return many;
    Flags *const fresh = many ? (Flags *)array_of(many, sizeof(Flags), 0x58e830, 0x58e840) : nullptr;
    if (many) {
        const int32_t both = many < rows.many ? many : rows.many;
        for (int32_t i = 0; i < both; i++) {
            Flags &to = fresh[i];
            const Flags &from = rows.all[i];
            to.unknown = from.unknown;
            freed(to.all);
            to.room = from.room;
            to.many = from.many;
            to.all = (uint32_t *)room_for_many((from.room >> 5) * 4);
            memcpy(to.all, from.all, (to.many + 31) >> 5 << 2);
            to.is_on = from.is_on;
        }
    }
    if (rows.all) {
        array_ended(rows.all, sizeof(Flags), 0x58e840);
        rows.all = nullptr;
    }
    rows.many = many;
    rows.all = fresh;
    return many;
}

// ---- 0xa8d8b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall path_copied(uint8_t *self) {   // piece after piece
    g_repeats_zzzzzx++;
    enum : uint32_t { PIECES = 0x40, PIECE = 0x40, HEIGHT = 0x18, LOWER = 0x1c, X = 0x34, Z = 0x38, PLACED = 0x1c };
    void *const copy = made_new(0x80, 0xa8be70, 0u, 0u, 0u);
    for (const Node *node = in<const Node *>(self, PIECES); node && node->next; node = node->next) {
        uint8_t *const made = (uint8_t *)made_new(0x298, 0xab8f50, 0u, 0u, 0u);
        tell(0xab45d0, made, node->value);
        of(0xaba180, made);
        void *const its = node->value;
        const int32_t height = in<int32_t>(its, HEIGHT) - in<int32_t>(its, LOWER), none = 0;
        int32_t where[6];
        of(0x843900, where);
        uint8_t *const piece = made + PIECE;
        ask(piece, PLACED, where);
        tell(0x843d60, piece, 1u, in<int32_t>(node->value, X) + where[0], in<int32_t>(node->value, Z) + where[1], &height, &none, 0u, 0xfu, 0x10u, 0u, 0u, 1u);
        tell(0xa8c1d0, copy, made);
    }
    return copy;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8541a0[] = {0x6a, 0xff, 0x68, 0x24, 0x16, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::DrawnEnded", 0x8541a0, first_0x8541a0, (&drawn_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x805fd0[] = {0x6a, 0xff, 0x68, 0xbe, 0xc6, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::KindReadBegun", 0x805fd0, first_0x805fd0, (&kind_read_begun), &g_repeats_zzzzzx);
static const uint8_t first_0xafdd70[] = {0x6a, 0xff, 0x68, 0x2b, 0xe5, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::WaterEnded", 0xafdd70, first_0xafdd70, (&water_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x5d04a0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x5d, 0x08, 0x56, 0x57, 0x8b, 0x7b};
REWRITE("RepeatsZZZZZX::PieceNumbered", 0x5d04a0, first_0x5d04a0, (&piece_numbered), &g_repeats_zzzzzx);
static const uint8_t first_0x47d570[] = {0x6a, 0xff, 0x68, 0x76, 0xdc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::SoundFadedInThere", 0x47d570, first_0x47d570, (&sound_faded_in_there), &g_repeats_zzzzzx);
static const uint8_t first_0xa59280[] = {0x6a, 0xff, 0x68, 0xc4, 0x22, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::SceneryWindowEnded", 0xa59280, first_0xa59280, (&scenery_window_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x607d00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa4, 0x95, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::OptionsKept", 0x607d00, first_0x607d00, (&options_kept), &g_repeats_zzzzzx);
static const uint8_t first_0x994ce0[] = {0x83, 0xec, 0x14, 0x53, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xa3, 0x53, 0xa7, 0xff, 0x8b};
REWRITE("RepeatsZZZZZX::LandIsFree", 0x994ce0, first_0x994ce0, (&land_is_free), &g_repeats_zzzzzx);
static const uint8_t first_0x67a410[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x9e, 0x94, 0x00, 0x00, 0x00, 0x8b, 0x06, 0xc1, 0xeb};
REWRITE("RepeatsZZZZZX::ButtonLooks", 0x67a410, first_0x67a410, (&button_looks), &g_repeats_zzzzzx);
static const uint8_t first_0x711ab0[] = {0x6a, 0xff, 0x68, 0x41, 0xb3, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::OptionsWindowEnded", 0x711ab0, first_0x711ab0, (&options_window_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x97e0a0[] = {0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x10, 0x8b, 0xd9, 0x57, 0x8b, 0xbb, 0xd8, 0x00};
REWRITE("RepeatsZZZZZX::TabChosen", 0x97e0a0, first_0x97e0a0, (&tab_chosen), &g_repeats_zzzzzx);
static const uint8_t first_0x4a3ed0[] = {0x6a, 0xff, 0x68, 0xb9, 0x08, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::RideNameCut", 0x4a3ed0, first_0x4a3ed0, (&ride_name_cut), &g_repeats_zzzzzx);
static const uint8_t first_0xb931d0[] = {0x6a, 0xff, 0x68, 0x89, 0x9b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::PathNameCut", 0xb931d0, first_0xb931d0, (&path_name_cut), &g_repeats_zzzzzx);
static const uint8_t first_0xbfab20[] = {0x6a, 0xff, 0x68, 0xd0, 0xe7, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::BufferBegun", 0xbfab20, first_0xbfab20, (&buffer_begun), &g_repeats_zzzzzx);
static const uint8_t first_0x5cf820[] = {0x83, 0xec, 0x1c, 0x8b, 0x44, 0x24, 0x20, 0x85, 0xc0, 0x89, 0x4c, 0x24, 0x14, 0x0f};
REWRITE("RepeatsZZZZZX::SeatsPassed", 0x5cf820, first_0x5cf820, (&seats_passed), &g_repeats_zzzzzx);
static const uint8_t first_0x5aa650[] = {0x83, 0xec, 0x0c, 0x89, 0x0c, 0x24, 0x8b, 0x4c, 0x24, 0x10, 0x8b, 0x81, 0xb4, 0x07};
REWRITE("RepeatsZZZZZX::SeatChosen", 0x5aa650, first_0x5aa650, (&seat_chosen), &g_repeats_zzzzzx);
static const uint8_t first_0xaf2330[] = {0x6a, 0xff, 0x68, 0x53, 0xd9, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::SoakedBar", 0xaf2330, first_0xaf2330, (&soaked_bar), &g_repeats_zzzzzx);
static const uint8_t first_0xa44b00[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0x81, 0xf9, 0x9c, 0x8c, 0xed, 0x01, 0x57};
REWRITE("RepeatsZZZZZX::ChoiceHeard", 0xa44b00, first_0xa44b00, (&choice_heard), &g_repeats_zzzzzx);
static const uint8_t first_0xadb1c0[] = {0x6a, 0xff, 0x68, 0xa6, 0xb6, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::BurstKindEnded", 0xadb1c0, first_0xadb1c0, (&burst_kind_ended), &g_repeats_zzzzzx);
static const uint8_t first_0xb5a840[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x0b, 0x67, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::AnimalFollowed", 0xb5a840, first_0xb5a840, (&animal_followed), &g_repeats_zzzzzx);
static const uint8_t first_0x5bd9d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x1b, 0x4b, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::TurnsBegun", 0x5bd9d0, first_0x5bd9d0, (&turns_begun), &g_repeats_zzzzzx);
static const uint8_t first_0x71e570[] = {0x6a, 0xff, 0x68, 0x5b, 0xbe, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::FenceMade", 0x71e570, first_0x71e570, (&fence_made), &g_repeats_zzzzzx);
static const uint8_t first_0xad16a0[] = {0x6a, 0xff, 0x68, 0x8f, 0xa3, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::PaintWindowEnded", 0xad16a0, first_0xad16a0, (&paint_window_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x826920[] = {0x6a, 0xff, 0x68, 0xd8, 0xef, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::SceneryPlaced", 0x826920, first_0x826920, (&scenery_placed), &g_repeats_zzzzzx);
static const uint8_t first_0xc03e00[] = {0x83, 0xec, 0x40, 0x53, 0x8a, 0x1d, 0x70, 0x31, 0x3d, 0x01, 0x33, 0xd2, 0x33, 0xc0};
REWRITE("RepeatsZZZZZX::MayBeDrawnOn", 0xc03e00, first_0xc03e00, (&may_be_drawn_on), &g_repeats_zzzzzx);
static const uint8_t first_0x98ab20[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8d, 0x5e, 0x08, 0x85, 0xdb, 0x57, 0x74, 0x2f, 0x8b};
REWRITE("RepeatsZZZZZX::ResearchAs", 0x98ab20, first_0x98ab20, (&research_as), &g_repeats_zzzzzx);
static const uint8_t first_0x733d90[] = {0x6a, 0xff, 0x68, 0x79, 0xcf, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::FenceShown", 0x733d90, first_0x733d90, (&fence_shown), &g_repeats_zzzzzx);
static const uint8_t first_0x81b100[] = {0x6a, 0xff, 0x68, 0x51, 0xde, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::GhostChoices", 0x81b100, first_0x81b100, (&ghost_choices), &g_repeats_zzzzzx);
static const uint8_t first_0xb117e0[] = {0x6a, 0xff, 0x68, 0xd0, 0x09, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::NamePlaced", 0xb117e0, first_0xb117e0, (&name_placed), &g_repeats_zzzzzx);
static const uint8_t first_0xab0380[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x83, 0xf8, 0x09, 0x57, 0x0f};
REWRITE("RepeatsZZZZZX::PathGoesOn", 0xab0380, first_0xab0380, (&path_goes_on), &g_repeats_zzzzzx);
static const uint8_t first_0x77bf40[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe0, 0x00, 0x00, 0x00, 0xa8, 0x40, 0x74, 0x0b, 0x6a};
REWRITE("RepeatsZZZZZX::WishSeenTo", 0x77bf40, first_0x77bf40, (&wish_seen_to), &g_repeats_zzzzzx);
static const uint8_t first_0xcc50e0[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0xf3, 0x67, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZX::ModelBegun", 0xcc50e0, first_0xcc50e0, (&model_begun), &g_repeats_zzzzzx);
static const uint8_t first_0xc1b480[] = {0x6a, 0xff, 0x68, 0xe3, 0xfc, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::PicturesFound", 0xc1b480, first_0xc1b480, (&pictures_found), &g_repeats_zzzzzx);
static const uint8_t first_0x6c4820[] = {0x6a, 0xff, 0x68, 0x38, 0x09, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::ChallengeEnded", 0x6c4820, first_0x6c4820, (&challenge_ended), &g_repeats_zzzzzx);
static const uint8_t first_0xa33ce0[] = {0x6a, 0xff, 0x68, 0x36, 0xd3, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::FinancesWindowEnded", 0xa33ce0, first_0xa33ce0, (&finances_window_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x733f00[] = {0x6a, 0xff, 0x68, 0xb9, 0xcf, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::FenceShownEnded", 0x733f00, first_0x733f00, (&fence_shown_ended), &g_repeats_zzzzzx);
static const uint8_t first_0x7bcdd0[] = {0x6a, 0xff, 0x68, 0xa6, 0x74, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::ParticlesMade", 0x7bcdd0, first_0x7bcdd0, (&particles_made), &g_repeats_zzzzzx);
static const uint8_t first_0x9bc740[] = {0x6a, 0xff, 0x68, 0x08, 0x31, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::DesignerNamed", 0x9bc740, first_0x9bc740, (&designer_named), &g_repeats_zzzzzx);
static const uint8_t first_0x5f21a0[] = {0x6a, 0xff, 0x68, 0xe8, 0x68, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::HeldThere", 0x5f21a0, first_0x5f21a0, (&held_there), &g_repeats_zzzzzx);
static const uint8_t first_0x9ca180[] = {0x6a, 0xff, 0x68, 0x48, 0x44, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::EmitterAdded", 0x9ca180, first_0x9ca180, (&emitter_added), &g_repeats_zzzzzx);
static const uint8_t first_0x58eb20[] = {0x6a, 0xff, 0x68, 0x8b, 0x14, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::FlagsSized", 0x58eb20, first_0x58eb20, (&flags_sized), &g_repeats_zzzzzx);
static const uint8_t first_0xa8d8b0[] = {0x6a, 0xff, 0x68, 0x16, 0x56, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZX::PathCopied", 0xa8d8b0, first_0xa8d8b0, (&path_copied), &g_repeats_zzzzzx);
