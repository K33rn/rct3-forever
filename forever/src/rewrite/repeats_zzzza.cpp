// Sixty-one more functions that ask what a thing refers to: lines, paths and tiles looked along, what is beside them shown, things begun as nothing yet, files
// read and written, words put together for windows, where cameras, shots and effects are turned.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzza;

enum : uint32_t { CARRIES = 0x130694c, FENCE = 0x13d05fc, COLOUR = 0x13ce47c, FIREWORK = 0x13ce600, PHOTO = 0x13ce570, GUEST = 0x12f4c64, LISTENERS = 0x10ec9e4, CAR_DESIGN = 0x12f5338 };

Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
void *several(uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); }
void *room_with_nothing(uint32_t size, uint32_t maker) {   // a thing made with nothing to start from
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, 0u, 0u, 0u) : nullptr;
}
struct Money : Text { explicit Money(int32_t sum) { ((void(__fastcall *)(Block *, int32_t, uint32_t))0x6be770)(&block, sum, 0); } };
Block wide_or_none(const char *text) { return text ? wide_text(text) : no_wide_text(); }
Block bytes_or_none(const char *text) { return text ? made_by(0xbcfb10, text) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
Block *part_of_bytes(const Block &text, Block *to, int32_t from, int32_t count) { return tell<Block *>(0xbd0e90, (void *)&text, to, from, count); }
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
void refers_to(uint8_t *reference, void *thing) {   // (to something else from here on)
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, thing));
}
void refers_to_none(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}
void *object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }
int32_t any_number() { return singleton<int32_t>(0x4751e0); }
struct Lent {   // a reference that a function gives back
    uint32_t words[7];
    ~Lent() { of(0x40f730, this); }
};
struct Asset {   // one of the game's own things found by name
    uint32_t words[16];
    Asset() {}
    Asset(const Asset &) = delete;
    ~Asset() { of(0xbd1880, words); }
};
struct Bits { uint32_t x, y, z; };   // (a place, whatever its numbers are)
void put_at(void *to, const void *from) { *(Bits *)to = *(const Bits *)from; }
struct Way { float x, y, z, w; };
constexpr float NO_W = 3.402823466e+38f;
constexpr Way UP = {0, 1, 0, NO_W};
struct alignas(16) Round {   // which way something is turned, and how often it has been since it was made square
    enum : int32_t { MANY = 100 };
    Way ways[3];
    int32_t turns = 0;
    Round() { for (Way &way : ways) way.w = NO_W; }
    explicit Round(const void *rows) : Round() { for (uint32_t i = 0; i < 3; i++) put_at(&ways[i], (const uint8_t *)rows + i * sizeof(Way)); }
    void squared() { tell(0xbedac0, this, &ways[2], &ways[1]); }
    void turned(uint32_t by, float angle) {
        tell(by, this, angle);
        if (++turns <= MANY) return;
        squared();
        turns = 0;
    }
    void to(void *rows) const { for (uint32_t i = 0; i < 3; i++) put_at((uint8_t *)rows + i * sizeof(Way), &ways[i]); }
};
enum : uint32_t { ABOUT_UP = 0xbeddc0, ABOUT_SIDE = 0xbede50 };
uint16_t *end_of(Block &text, uint32_t more) {   // (with room for so many after it)
    room_for(text, text->length + more + 1);
    return text->wide + text->length;
}
void joined_on(Block &text, const Block &its) {
    const uint32_t length = its->length;
    uint16_t *const end = end_of(text, length);
    uint32_t i = 0;
    for (; i < length && its->wide[i]; i++) end[i] = its->wide[i];
    end[i] = 0;
    text->length += length;
}
void *shader(const char *name) {
    enum : uint32_t { SHADERS = 0x13d0e04 };
    const Text its(made_by(0xbcfb10, name));
    return tell<void *>(0xbdf160, at<void *>(SHADERS), &its);
}
const Block *slashed_path(const Text &name, const void *folder, Text &with_slash, Text &whole) {
    return tell<const Block *>(0x403bb0, tell<void *>(0x403be0, (void *)folder, &with_slash, "\\"), &whole, &name);
}
template <class T> const T *points(const void *of, uint32_t offset) { return in<const T *>((void *)of, offset); }
void *paths() { return singleton(0x40a010); }
void *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
void *the_park_itself() { return at(0x1306194) ? at<void *>(0x1306194) : singleton(0x708520); }

// ---- 0x5359d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_queue(uint8_t *self, int32_t which, void *who) {   // whether someone stands in the line already, or there is a place near its end
    g_repeats_zzzza++;
    struct Stands { Stands *next, *prev; uint8_t *who; };
    struct Line { Stands *first; uint32_t unknown[2]; uint32_t unknownc; Stands *last; };
    enum : uint32_t { OPEN = 2, IS_FULL = 0x3c, IS_SHUT = 0x5c, MANY = 0x138, IS_LONG = 0x13c, STANDS_AT = 0x80, PATH = 0x13063a0 };
    enum : int32_t { NEAR_END = 6, A_LONG_WAY = 20 };
    void *const gate = self + 0x140;
    if (in(self, 0x70) != OPEN || ask<uint8_t>(gate, IS_FULL) || ask<uint8_t>(gate, IS_SHUT) || which >= ask<int32_t>(self, MANY)) return 0;
    void *const queue = tell<void *>(0x532dc0, self, which);
    const auto line = [queue] { return of<Line *>(0x557bb0, queue); };
    const auto visitor = [](const Stands *one) { return of<void *>(0x4712b0, other<PERSON>(one->who, 0)); };
    if (who)
        for (const Stands *one = line()->first; one->next; one = one->next) {
            void *const its = visitor(one);
            if (its && of<void *>(0x758b10, its) == who) return 1;
        }
    void *const begins = of<void *>(0x557b70, queue);
    const auto last = [line] { return line()->last; };
    if (!last()->prev) return 1;
    if (!visitor(last())) return 1;
    int32_t left = NEAR_END;
    if (ask<uint8_t>(self, IS_LONG)) left = A_LONG_WAY;
    void *path = nullptr;
    for (const Stands *one = last(); one && one->prev; one = one->prev) {
        if (path && begins && of<void *>(0x7291a0, path) == begins) return 1;
        if (!--left) return 0;
        uint8_t *const person = other<PERSON>(one->who, 0);
        Bits where;
        put_at(&where, person + STANDS_AT);
        if (void *const under = tell<void *>(0x71b370, paths(), &where, 0u)) path = part_in(under, PATH);   // (where there is nothing, the last one still)
    }
    return 1;
}

// ---- 0x8175a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { TILE = 0x130b540, SIDE_CLASS = 0xf75b08, SIDE_KEPT = 0x8156c0 };
struct Side {   // what is beside a tile, and on which of its sides it is itself
    Reference tile;
    int32_t which = -1;
    explicit Side(void *what) {
        in_place::reference_to((uint32_t *)this, what);
        in(this, 0) = SIDE_CLASS;
        in<void *>(this, 0x14) = what;
        ((uint8_t *)this)[0x18] = 1;
    }
    Side(const Side &) = delete;
};
static_assert(sizeof(Side) == 0x20);
void __thiscall water_tile_begun(uint8_t *self, void *what) {   // beside what is there already, on a side that is free
    g_repeats_zzzza++;
    enum : int32_t { SIDES = 4 };
    tell(0x816100, self, what);
    in(self, 0x70) = 1;
    struct First : Side {
        First() : Side(nullptr) {}
        ~First() { of(0x40f730, this); }
    };
    void *const found = of<void *>(0x81f040, what);
    First beside;
    kept_anew((uint8_t *)&beside, SIDE_CLASS, found, SIDE_KEPT);
    beside.which = any_number() % SIDES;
    int32_t own = singleton<Exact>(0x475180) < 0.5f ? beside.which : (beside.which + 1) % SIDES;
    while (!tell<uint8_t>(0x8211f0, beside.tile.its<TILE>(), beside.which, own, self, 0u, 1u))
        if (++own >= SIDES) own = 0;
}

// ---- 0xcae420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall whole_path(void *self, Block *to, const Block *file) {   // from the game's folder on, when it is not whole already
    g_repeats_zzzza++;
    Text path;
    tell(0xcadf80, self, &path, file);
    if (!of<uint8_t>(0xcad810, self)) {
        Text whole;
        text_shared(path.block, *((const Block *(__fastcall *)(Text *, const char *, const Text *))0x438960)(&whole, singleton<const char *>(0xc03a80), &path));
    }
    of(0xcae150, to, &path);
    return to;
}

// ---- 0x9dbb10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shot_cost_shown(uint8_t *self) {   // of one, and of all there are
    g_repeats_zzzza++;
    enum : uint32_t { FOR_ONE = 0x12f8af0, FOR_ALL = 0x12fb170 };
    int32_t cost;
    {
        const Text none(no_wide_text());
        const uint32_t chosen = in(in<void *>(self, 0xf0), 0x278);
        cost = ((int32_t(__fastcall *)(uint32_t, uint32_t))0x9d9c40)(in(self, 0x130), in(self, 0xf4 + chosen * 4));
    }
    const auto shown = [self](uint32_t start, uint32_t where, auto sum) {
        Text says(wide_or_none(at<const uint16_t *>(start)));
        the_park();
        {
            const Money its(sum());
            joined_on(says.block, its.block);
        }
        text_shared(in<Block>(in<void *>(self, where), 0x114), says.block);
        if (where == 0x120) of(0x659c70, self);
    };
    shown(FOR_ONE, 0x11c, [cost] { return cost; });
    shown(FOR_ALL, 0x120, [cost, self] { return in<int32_t>(self, 0x118) * cost; });
}

// ---- 0x741740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall vet_called(uint8_t *animal) {   // a keeper with a dart for it
    g_repeats_zzzza++;
    enum : uint32_t { DOES = 0xd, WITH_CARE = 3, SPEEDS = 0xfc35d8, MOVES = 0x9c };
    uint8_t *const keeper = ((uint8_t * (__fastcall *)(uint32_t))0x741280)(0);
    tell(0x7cd220, keeper, (uint32_t)DOES, (uint32_t)WITH_CARE);
    refers_to(keeper + 0x1bc, animal);
    in(keeper, 0x520) = 0;
    in(keeper, 0x51c) = 2;
    in(keeper, 0x11c) = 0x158;
    in(keeper, 0x318) = 0x157;
    in(keeper, 0x94) = 1;
    in(keeper, 0x52c) = in(animal, 0x180);
    tell(0xb88300, animal, keeper + 0x50);
    const auto moves = [keeper]() -> uint32_t {
        switch (in(keeper, 0x51c)) {
        case 1: return 0x151;
        case 2: return 0x15a;
        }
        return 0;
    };
    const uint32_t how = moves();
    in(keeper, 0xb8) = how;
    in(keeper, 0xbc) = at(SPEEDS + how * 4);
    ask(keeper, MOVES, 0u);
    return keeper;
}

// ---- 0x820740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tiles_beside_found(uint8_t *self) {   // those at the same height on each side
    g_repeats_zzzza++;
    enum : uint32_t { SIDES = 0x6c, EACH = 0x1c, ALL = 0x130b504, FIRST = 0x130b51c, END = 0x130b520, HEIGHT = 0xfc, X = 0xf8, Y = 0xf9 };
    enum : uint32_t { NEXT_Y, NEXT_X_BACK, NEXT_Y_BACK, NEXT_X };
    const auto side = [self](uint32_t which) { return self + SIDES + which * EACH; };
    for (uint32_t i = 0; i < 4; i++) kept_anew<true>(side(i), SIDE_CLASS, nullptr, SIDE_KEPT);
    if (at(0x130b508) == at(0x130b514)) return;
    uint8_t **const all = at<uint8_t **>(ALL) + at(FIRST);
    for (uint8_t **one = all; one < at<uint8_t **>(ALL) + at(END); one++) {
        uint8_t *const tile = *one;
        if (!tile || in<float>(self, HEIGHT) != in<float>(tile, HEIGHT)) continue;
        const int32_t x = tile[X] - self[X], y = tile[Y] - self[Y];
        const auto is_at = [&](uint32_t which) { kept_anew(side(which), SIDE_CLASS, tile, SIDE_KEPT); };
        if (x == 1 && !y) is_at(NEXT_X);
        else if (x == -1 && !y) is_at(NEXT_X_BACK);
        else if (!x && y == -1) is_at(NEXT_Y_BACK);
        else if (!x && y == 1) {
            Lent its;
            tell(0x815910, &its, tile);
            tell(SIDE_KEPT, side(NEXT_Y), &its);
        }
    }
}

// ---- 0xc66730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall debug_value_drawn(uint8_t *self, uint32_t about) {   // (what it says it is, where it is)
    g_repeats_zzzza++;
    enum : uint32_t { SAYS = 0, WHERE = 0x70, HIDDEN = 0x80000, STYLE = 0x13e6d00, USUAL_SIZE = 0x13e6d08 };
    char words[0x80];
    ask(in<void *>(self, 0xf0), SAYS, words, (uint32_t)sizeof words);
    if (in(self, 0x1c) & HIDDEN) return;
    struct { uint32_t left, unknown4, unknown8, bottom; } box;
    ask(self, WHERE, &box, about);
    void *const letters = in<void *>(at<void *>(STYLE), 0x108);
    const uint32_t size = in<float>(self, 0xd0) == 0 ? at(USUAL_SIZE) : in(self, 0xd0);
    struct { uint32_t x, y; } from = {box.left, box.bottom};
    if (tell<uint8_t>(0xbd1420, self + 0xb4, 0u)) in<float>(&from, 4) = (float)(in<float>(&from, 4) - (Exact)in<float>((void *)&size, 0) * in<float>(in<void *>(self, 0xbc), 4));
    const Text says(wide_text(words));
    tell(0xc5dae0, self, letters, &says, &from, size, in(self, 0xb0), 0u);
}

// ---- 0xc33730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Unnamed : Text { Unnamed() { tell(0xbd05b0, this, 0u); } };
enum : uint32_t { BLACK = 0xff000000 };
void *words_shown(const char *words) {
    void *const room = memory(0xf0);
    if (!room) return nullptr;
    const Text its(wide_text(words));
    return tell<void *>(0xc661d0, room, &its, (uint32_t)BLACK, 0u);
}
uint8_t *__thiscall value_line_begun(uint8_t *self, const char *name, void *value, uint8_t is_changed) {
    g_repeats_zzzza++;
    enum : uint32_t { LETTERS = 8, WIDE = 0x80 };
    {
        const Unnamed none;
        tell(0xc6ac40, self, &none);
    }
    in(self, 0) = 0xfb06c8;
    in(self, 0x100) = in(self, 0x104) = 0;
    self[0x108] = 0;
    self[0x109] = is_changed;
    void *&shows = in<void *>(self, 0x104);
    if (!value) shows = words_shown("...");
    else if (void *const room = memory(0x100)) {
        const Unnamed none;
        shows = tell<void *>(0xc686c0, room, &none, (uint32_t)LETTERS, value, (uint32_t)BLACK, (uint32_t)WIDE);
    } else shows = nullptr;
    if (name) in<void *>(self, 0x100) = words_shown(name);
    return self;
}

// ---- 0x77d970 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_goes_near(uint8_t *self) {   // a little further on the way of the first of them
    g_repeats_zzzza++;
    enum : uint32_t { PATHS = 0x130625c, STEPS = 0x198, MANY = 0x19e, AT = 0x1a0 };
    if (!other<GUEST>(self, 0x1a4)) return;
    uint8_t *const first = in(self, 0x48) ? part_of(self + 0x50, MEMBER) : nullptr;
    int32_t further = any_number() % 3 + 2;
    const auto now = [first] { return (int32_t)in<int16_t>(first, AT); };
    if (now() + further >= in<int16_t>(first, MANY)) further = 0;
    if (!at(PATHS)) {
        at<void *>(PATHS) = room_with_nothing(0xd0, 0x7232c0);
        made_known(at<void *>(PATHS));
    }
    const uint8_t *const step = points<uint8_t>(first, STEPS) + (now() + further) * sizeof(Way);
    uint32_t unused;
    kept_anew(self + 0x1c4, 0xf6c74c, tell<void *>(0x71b370, at<void *>(PATHS), step, &unused), 0x75ae10);
}

// ---- 0x98bf10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void marked_changed(uint8_t *view, uint32_t which) { view[0x1a4] |= view[0x1a7] ? which | 2 : 2; }
void shot_turned(uint8_t *self, float by) {   // what will be fired, before it is
    enum : uint32_t { VIEW = 0x54, IS_FIXED = 0x20a };
    if (!self[IS_FIXED]) {
        uint8_t *const rows = self + VIEW + 0x120;
        Round as(rows);
        as.turns = in<int32_t>(rows, 0x30);
        as.turned(ABOUT_UP, by);
        as.to(rows);
        in(rows, 0x30) = as.turns;
        marked_changed(self + VIEW, 1);
    }
    of(0x98bc80, self - 0xc);
}
enum : uint32_t { STEP = 0x10f0cdc };
void __fastcall shot_turned_left(uint8_t *self) {
    g_repeats_zzzza++;
    in<float>(self, 0x224) = (float)((Exact)at<float>(STEP) + in<float>(self, 0x224));
    shot_turned(self, at<float>(STEP));
    of(0x503930, self);
}

// ---- 0x98c090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shot_turned_right(uint8_t *self) {
    g_repeats_zzzza++;
    in<float>(self, 0x224) = (float)((Exact)in<float>(self, 0x224) - at<float>(STEP));
    shot_turned(self, -at<float>(STEP));
    of(0x5039f0, self);
}

// ---- 0x4c8cc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void ended_at(uint8_t *self, uint32_t offset) {
    deleted(in<void *>(self, offset));
    in(self, offset) = 0;
}
void __fastcall ride_page_ended(uint8_t *self) {
    g_repeats_zzzza++;
    static const uint32_t TABLES[][2] = {{0, 0xf32930}, {4, 0xf3291c}, {0xd4, 0xf32918}, {0xe8, 0xf32904}, {0xf0, 0xf328d8}, {0x154, 0xf328d0}, {0x15c, 0xf328c8}};
    tables_set(self, TABLES);
    for (uint32_t i = 0; i < 6; i++) ended_at(self, 0x164 + i * 4);
    ended_at(self, 0x17c);
    ended_at(self, 0x160);
    in(self, 0x15c) = 0xf328c0;
    of(0xcd2b50, self + 0x154);
    of(0x63a030, self);
}

// ---- 0xb04200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void refers_to_none_yet(uint8_t *kept, uint32_t table) {   // (one that keeps what it refers to as well)
    in_place::reference_null((uint32_t *)kept);
    in(kept, 0) = table;
    in(kept, 0x14) = 0;
    kept[0x18] = 1;
}
void list_begun(uint8_t *list) {   // with nothing in it, its own beginning and end
    uint8_t *const last = list + 0xc;
    in(list, 8) = in(last, 8) = 0;
    in<void *>(list, 0) = last;
    in(list, 4) = 0;
    in<void *>(list, 0x10) = list;
    in(last, 0) = 0;
}
void files_held() { singleton(0xbdadc0); }
void files_let_go() { singleton(0xbd9fa0); }
struct Source {   // what a table of names is read from
    uint32_t words[14];
    Source() {}
    Source(const Source &) = delete;
    ~Source() { of(0xbd99e0, words); }
};
void read_into(void *table, uint32_t which, const void *from) { tell(0xbd9d20, tell<void *>(0xbdbe60, table, which), from); }
void read_from_file(void *table, uint32_t opener, const void *path) {
    Source file;
    const auto as_now = [](uint8_t *area, void *now) -> void { tell(0xbd9c10, area, now); };
    const uint32_t made = call_in_place_fast(opener, (uint32_t)(uintptr_t)file.words, (uint32_t)(uintptr_t)path, 0x34, as_now, table);
    read_into(table, 0, (void *)made);
}
void read_from(void *table, uint32_t which, uint32_t global) {
    Source its;
    tell(0xbd9ba0, its.words, global);
    read_into(table, which, its.words);
}
uint8_t *__thiscall dart_camera_begun(uint8_t *self, uint8_t *maker) {   // the view from the helicopter, and the sight on it
    g_repeats_zzzza++;
    enum : uint32_t { VIEW = 0x50, FILES = 0x280, NAME = 0x2b8, SIGHT = 0x2d4, QUARTER = 0x3f490fdb, NEAREST = 0x3d4ccccd, GREY = 0xff7f7f7f, IS_SHOWN = 1 };
    static const uint32_t TABLES[][2] = {{0, 0xf972f8}, {4, 0xf972f0}, {0xc, 0xf97270}, {0x14, 0xf97268}};
    tell(0xcd2b30, self + 4, at(0x10ec9f8));
    of(0x4b4740, self + 0xc);
    tables_set(self, TABLES);
    in(self, 0x40) = 0;
    of(0xcd7bb0, self + VIEW);
    in(self, 0x200) = in(self, 0x204) = 0;
    self[0x208] = 1;
    refers_to_none_yet(self + 0x20c, 0xf29584);
    self[0x228] = 0;
    list_begun(self + 0x22c);
    for (const uint32_t none : (const uint32_t[]){0x25c, 0x26c, 0x27c}) in<float>(self, none) = NO_W;
    of(0xbdbd90, self + FILES);
    of(0xbd1550, self + NAME);
    in(self, NAME) = 0xf2951c;
    in(self, SIGHT) = 0;
    self[0x2d8] = self[0x2e0] = 0;
    refers_to_none_yet(self + 0x2e4, 0xf29584);
    in<float>(self, 0x33c) = NO_W;
    in(self, 0x340) = 0;
    ::made_known(maker, 0x13ce694, 0x1400128, 4);
    at<void *>(0x13ce688) = self;
    uint8_t *const view = self + VIEW;
    in<uint16_t>(view, 0x1a4) |= 3;
    view[0x1a6] = 0;
    in(view, 0x190) = QUARTER;
    in(view, 0x188) = NEAREST;
    {
        Asset its;
        tell(0xbd14e0, self + NAME, tell<const void *>(0x44e2a0, &its, "HelicopterDartCamMode", self + FILES, 1u));
    }
    files_held();
    read_from_file(self + FILES, 0xbdaa50, "WildAnimals\\Helicopter\\Helicopter");
    read_from(self + FILES, 1, 0x13d0e0c);
    files_let_go();
    void *const room = memory(0x190);
    const auto sight = [self]() -> uint8_t *& { return in<uint8_t *>(self, SIGHT); };
    sight() = room ? tell<uint8_t *>(0x86d3a0, room, in(self, NAME + 8), 0xbu, 0u, 0u, 1u, 0u, 0u) : nullptr;
    tell(0x86d130, sight(), 5u);
    tell(0x860320, sight(), (uint32_t)GREY);
    if (!(sight()[0x14] & IS_SHOWN)) tell(0x861050, sight(), 1u);
    return self;
}

// ---- 0xa4bb00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall size_chosen(uint8_t *self, uint32_t which) {   // (and the button made to fit what it says)
    g_repeats_zzzza++;
    enum : uint32_t { WINDOWS = 0x1342900, NAMED = 0xf8, STAYS_IN = 6 };
    struct Box { float left, top, right, bottom; };
    const auto button = [self] { return in<void *>(self, 0xf8); };
    Text says;
    ask(at<void *>(WINDOWS), NAMED, &says, in(self, 0xe4));
    in(self, 0xe4) = which;
    text_shared(in<Block>(button(), 0x114), says.block);
    of(0x6b0990, button());
    Box box = {105, 3, 240, 97};
    float by[2];
    tell(0xa452e0, at<void *>(WINDOWS), by);
    const Box here = {(float)((Exact)box.left * by[0]), (float)((Exact)box.top * by[1]), (float)((Exact)box.right * by[0]), (float)((Exact)box.bottom * by[1])};
    tell(0xbe7450, &box, &here);
    tell(0x6b1640, button(), (uint32_t)STAYS_IN, self, &box);
    tell(0xa4b8f0, self, &says, (float)((Exact)box.right - box.left));
}

// ---- 0x682a20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall drag_ended(uint8_t *self) {
    g_repeats_zzzza++;
    enum : uint32_t { LETS_MOUSE_GO = 0xf26350, NOW = 0x12f8404, DESK = 0x12f83f0, FORGETS = 0x10 };
    static const uint32_t TABLES[][2] = {{0, 0xf51470}, {4, 0xf5145c}, {0xd4, 0xf51454}};
    tables_set(self, TABLES);
    self[0x264] = 1;
    at<int(__stdcall *)()>(LETS_MOUSE_GO)();
    const auto owner = [self] { return in<void *>(self, 0xdc); };
    if (owner()) ask(owner(), FORGETS, self);
    if (owner()) in(owner(), 4) = 0;
    at(NOW) = 0;
    if (self[0x258]) {
        tell(0x680a40, at<void *>(DESK), self + 0x25c);
        of(0x6afc20, in<void *>(at<void *>(DESK), 0xdc));
    }
    of(0x6b36d0, self + 0x1b0);
    of(0x6b36d0, self + 0x108);
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0xa03ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Loaded {   // the thing that is in a file
    uint32_t its[5];
    explicit Loaded(const void *path) { of(0x803d30, its, path); }
    Loaded(const Loaded &) = delete;
    ~Loaded() { of(0x40f730, its); }
    void *object() { return object_of(its); }
};
void *__thiscall show_loaded(void *self, const Block *name) {
    g_repeats_zzzza++;
    enum : uint32_t { SAVED_SHOW = 0x1341dc4 };
    const auto its = [self, name] {
        Text start, whole;
        return Loaded(tell<const void *>(0x403be0, tell<void *>(0x403bb0, self, &start, name), &whole, ".dat")).object();
    };
    return part_or_none(its(), SAVED_SHOW);
}

// ---- 0x4659b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall search_begun(uint8_t *self) {
    g_repeats_zzzza++;
    enum : uint32_t { SEARCH = 0x1106e6c };
    void *const room = memory(0x58);
    void *const made = room ? tell<void *>(0x463ca0, room, 0u, 0u, 0u, self) : nullptr;
    kept_anew(self + 0x14, 0xf2a7c8, made, 0x460200);
    made_known(other<SEARCH>(self, 0x14));
}

// ---- 0x523910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thrusters_set(uint8_t *self, uint8_t are_on) {
    g_repeats_zzzza++;
    enum : uint32_t { NO_THRUST = 0x12f539c, ARE_ON = 0x80 };
    if (part_or_none(other<CAR>(self, 0x168), NO_THRUST)) return;
    uint32_t &flags = in(self, 0x39c);
    if (are_on == (flags >> 7 & 1)) return;
    if (!are_on) {
        of(0x511470, self);
        return;
    }
    for (uint32_t i = 0; i < 3; i++) tell(0x51e5d0, self, self + 0x944 + i * 8, 4 + i);
    flags |= ARE_ON;
}

// ---- 0x4ce9b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall seat_choice_named(uint8_t *self, Block *to, int32_t which) {   // of those there are for this one: each kind only when it may be had
    g_repeats_zzzza++;
    enum : uint32_t { LOOKS_OUT = 0x1303284, SPEEDS_UP = 0x13002b8, SLOWS_DOWN = 0x12fae98, SPINS = 0x12fc2f4, STAYS = 0x13000f8 };
    const auto train = [self] { return other<TRAIN>(self, 0x34); };
    void *const car = tell<void *>(0x561240, tell<void *>(0x5a7300, train(), in(self, 0x50)), in(self, 0x54));
    const auto says = [to](uint32_t words) {
        *to = wide_or_none(at<const uint16_t *>(words));
        return to;
    };
    const auto may_turn = [car] { return in<int32_t>(car, 0x8c0) > 0; };
    if (may_turn() && !which--) return says(LOOKS_OUT);
    if (of<uint8_t>(0x5aa810, train()) && !which--) return says(self[0x5c] ? SPEEDS_UP : SLOWS_DOWN);
    if (may_turn() && !which) return says(self[0x5d] ? SPINS : STAYS);
    *to = wide_text("");
    return to;
}

// ---- 0x811860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall terrain_mask_begun(uint8_t *self) {
    g_repeats_zzzza++;
    enum : uint32_t { SQUARES = 9, SIZE = 0x200 };
    nothing_at(self, 0, 0xc);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + 0x10, 0xc, 3, 0x80e150, 0x811820);
    nothing_at(self, 0x44, 0x4c);
    nothing_at(self, 0x58, 0x94);
    in(self, 0x34) = in(self, 0x38) = SQUARES;
    in(self, 0x3c) = in(self, 0x40) = SIZE;
    in<void *>(self, 0x50) = shader("AlphaMaskBitmap");
    in<void *>(self, 0x54) = shader("AlphaMaskFadeBitmap");
    of(0x80df00, self);
    return self;
}

// ---- 0x456aa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall friends_saved(uint8_t *self) {   // the names of them, in a file
    g_repeats_zzzza++;
    struct Saved {
        uint32_t words[20];
        Saved() { tell(0x4564d0, this, 0u, 0u, 0u); }
        ~Saved() { of(0x456980, this); }
    } saved;
    made_known(&saved);
    tell(0x4569e0, &saved, self);
    const auto path = [self] {
        Text whole;
        const Text name(wide_text("RCT3.fc"));
        Text start;
        slashed_path(name, self + 8, start, whole);
        return whole.handed_over();
    };
    Text file(path());
    call_in_place(0x804d50, &file, 0x14, [](uint8_t *area, void *what) { in_place::reference_to((uint32_t *)area, what); }, &saved);
}

// ---- 0x59dc60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall path_piece_added(uint8_t *self, void *before) {   // to a line, after one of its pieces or before all of them
    g_repeats_zzzza++;
    enum : uint32_t { FIRST = 0x6c, LAST = 0x88, KEEPS = 0x560f00, CLASS = 0xf3b08c };
    void *const made = room_with_nothing(0x160, 0x5e1750);
    const auto after = [](void *piece) { return of<void *>(0x5d49d0, piece); };
    const auto goes_before = [](void *piece, void *what) { tell(0x5d7c70, piece, what); };
    const auto goes_after = [](void *piece, void *what) { tell(0x5d7bc0, piece, what); };
    tell(0x5d7b10, made, self);
    if (before) {
        goes_before(made, after(before));
        if (after(made)) goes_after(after(made), made);
        goes_after(made, before);
        goes_before(before, made);
    } else {
        void *const first = other<LINE>(self, FIRST);
        goes_before(made, first);
        if (first) goes_after(first, made);
    }
    if (!of(0x5d4a90, made)) kept_anew(self + FIRST, CLASS, made, KEEPS);
    if (!after(made)) kept_anew(self + LAST, CLASS, made, KEEPS);
    return made;
}

// ---- 0x51e5d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Jet {   // what comes out of a car, in the middle and around it
    uint32_t many;
    float first, second, third, fourth, spread, speed, below;
    uint32_t last;
};
void *jet_made(void *effects, const Jet &its, const void *from) {
    return tell<void *>(0x950e10, effects, its.many, 0.05f, its.first, its.second, its.third, its.fourth, 0u, 0u, 0u, from, its.spread, its.speed, 0u, its.below, 2e30f, 0u, its.last);
}
void __thiscall jets_begun(uint8_t *self, void *places, uint32_t how) {
    g_repeats_zzzza++;
    enum : uint32_t { EFFECTS = 0x133a380 };
    struct Place { uint32_t unknown; void *middle, *around; uint32_t unknownc[5]; };
    static_assert(sizeof(Place) == 0x20);
    struct Kind { bool has_middle, has_around; Jet middle, around; };
    static const Kind STRONG = {true, true, {7, 2, 2, 0.5f, 1, 0.5f, 3, 0, 1}, {5, 2, 1, 0.5f, 1, 0.5f, 3, 0, 0}},
                      WEAKER = {true, true, {7, 0.8f, 1, 0.5f, 1, 0.5f, 3, 0, 0}, {5, 0.8f, 0.5f, 0.5f, 1, 0.5f, 3, 0, 0}},
                      SMALL = {true, true, {7, 0.2f, 0.3f, 0, 1, 0.5f, 3, 0.15f, 1}, {7, 0.2f, 0.15f, 0.5f, 1, 0.5f, 3, 0.15f, 0}},
                      SINKS = {true, false, {6, 0.7f, 0.5f, 0.05f, 0.7f, 0.2f, -0.3f, -0.15f, 0}, {}}, NOTHING = {};
    const auto kind = [how]() -> const Kind & {
        switch (how) {
        case 1: return STRONG;
        case 2: return WEAKER;
        case 3: return SMALL;
        case 6: return SINKS;
        }
        return NOTHING;
    };
    const Kind &its = kind();
    void *const effects = at<void *>(EFFECTS);
    for (int32_t i = 0; i < in<int32_t>(places, 4); i++) {
        const auto place = [places, i]() -> Place & { return in<Place *>(places, 0)[i]; };
        alignas(16) Way from, also, ahead;
        from.w = also.w = ahead.w = NO_W;
        tell(0x51b590, self, &place(), &ahead, &from, how);
        put_at(&also, &from);
        const auto begun = [&](void *&kept, const Jet &jet, const Way &where) {
            kept = jet_made(effects, jet, &where);
        };
        if (its.has_middle) {
            begun(place().middle, its.middle, from);
            tell(0x94ddd0, effects, place().middle, &ahead);
        }
        if (its.has_around) {
            begun(place().around, its.around, also);
            tell(0x94ddd0, effects, place().around, &ahead);
        }
    }
}

// ---- 0x72ed10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall path_piece_shown(uint8_t *self) {   // as what is beside it wants: another in place of what is shown, unless that is right already
    g_repeats_zzzza++;
    enum : uint32_t { STAIRS = 0x1306444, SHAPE = 0x30, IS_A_SLOPE = 3, GOES_DOWN = 2, GOES_UP = 5 };
    struct Colours { uint32_t first, second, third; };
    uint8_t turned = 0;
    uint8_t *const design = tell<uint8_t *>(0x71ec30, paths(), self, &turned);
    uint8_t *const shown = part_of(self + 0xac, ATTRACTION);
    Colours colours = {};
    bool has_colours = false;
    const auto has_all = [&](const void *from) {
        colours = *(const Colours *)from;
        has_colours = true;
    };
    const auto is_right = [&] {
        if (in(shown, 0x9c) != in(design, 0xcc) || in(shown, 0xac) != turned) return false;
        const uint32_t height = in(self, 0xa4) - (self[0x60] == GOES_DOWN ? 2 : self[0x60] == GOES_UP ? 1 : 0);
        return in(shown, 0xa8) == height && in(shown, 0xa0) == self[0x88] && in(shown, 0xa4) == self[0x89] && ask(self, SHAPE) != IS_A_SLOPE;
    };
    if (shown) made_known(shown);
    const bool goes = shown && !is_right();
    if (goes) {
        has_all(shown + 0xcc);
        of(0x72caf0, self);
    } else if (part_of(self + 0xd8, STAIRS)) has_all(of<const void *>(0x736010, of<void *>(0x7291a0, self)));
    if (design && (goes || !shown)) {
        uint8_t *const made = tell<uint8_t *>(0x71bb40, paths(), self, design, (uint32_t)turned);
        if (made) {
            refers_to(made + 0xb8, self);
            if (has_colours) tell(0x82fb30, made, 0u, &colours);
        }
        refers_to(self + 0xa8, made);
    }
    tell(0x72e7c0, self, 0u);
}

// ---- 0x870010 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_item_said(uint8_t *self) {   // what it is, and what it costs when it costs something
    g_repeats_zzzza++;
    enum : uint32_t { COSTS = 0, NAME = 8, SAYS = 0x158 };
    uint8_t *const item = part_of(self - 0x2c + 4, DISPLAY);
    const auto cost = [item] { return ask<int32_t>(item + 0x40, COSTS); };
    struct Sum : Text { explicit Sum(int32_t much) { its = ((const Block *(__fastcall *)(Text *, int32_t))0x6bef60)(this, much); } const Block *its; };
    const auto says = [self](const void *words) { tell(0x6ae070, self - SAYS, words); };
    Text name;
    if (cost() <= 0) {
        says(ask<const void *>(item + 0x44, NAME, &name));
        return;
    }
    {
        const Sum sum(cost());
        Text its, start, whole;
        says(joined(*joined(*ask<const Block *>(item + 0x44, NAME, &its), &start.block, " : "), &whole.block, *sum.its));
    }
    const Sum sum(cost());
    tell(0x41bea0, in<void *>(self - 0x14, 0), sum.its);
}

// ---- 0x9ab8b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall show_buttons_coloured(uint8_t *self) {   // by turns light and dark, but for the one that is chosen
    g_repeats_zzzza++;
    enum : uint32_t { CHOSEN = 0x10f0da8, LIGHT = 0x10f0d94, DARK = 0x10f0d9c, LISTS = 0x1341408, KINDS = 3, IS_FAINT = 0x18 };
    constexpr float SEEN = 1, HALF_SEEN = 0.5f;
    const auto coloured = [](void *button, bool is_chosen, bool is_light) { tell(0x6ad0b0, button, at(is_chosen ? CHOSEN : is_light ? LIGHT : DARK)); };
    const auto is_it = [self](const void *name) { return !tell(0xbce970, self + 0x110, name); };
    for (uint32_t kind = 0; kind < KINDS; kind++) {
        void *const list = at<uint8_t *>(LISTS) + 0xc;
        bool is_light = false;
        for (int32_t i = 0; i < in<int32_t>(list, 4); i++) {
            uint8_t *const one = in<uint8_t **>(list, 0)[i], *const like = in<uint8_t *>(one, 0xe8);
            if (in(like ? like : one, 0xf0) != kind) continue;
            is_light = !is_light;
            coloured(in<uint8_t **>(list, 0)[i], is_it(one + 0xe4), is_light);
        }
    }
    void *const page = in<void *>(self, 0xe4);
    void *const picked = page ? in<void *>(page, 0xf4) : nullptr;
    void *const show = picked ? of<void *>(0x98a670, picked) : nullptr;
    if (!show) return;
    bool is_light = false;
    for (int32_t i = 0; i < in<int32_t>(self, 0x124); i++) {
        is_light = !is_light;
        const auto button = [self, i] { return in<uint8_t **>(self, 0x120)[i]; };
        const auto is_chosen = [&] {
            Text number, name;
            const Block *const digits = ((const Block *(__fastcall *)(Text *, int32_t))0xcd23d0)(&number, i);
            return is_it(((const void *(__fastcall *)(Text *, const char *, const Block *))0x403ce0)(&name, "_SE_", digits));
        };
        coloured(button(), is_chosen(), is_light);
        const bool is_heard = of<uint8_t>(0x981700, one_of(show, 0x54, i).its<FIREWORK>() + 0x40);
        in<float>(button(), 0xc4) = is_heard ? SEEN : HALF_SEEN;
        uint32_t &looks = in(button(), 0x94);
        looks = is_heard ? looks & ~IS_FAINT : looks | IS_FAINT;
    }
}

// ---- 0xb32e20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *file_read_begun(uint8_t *self, const Block *name, uint32_t table, uint32_t second) {   // what reads one, from its beginning
    enum : uint32_t { AT_ONCE = 0x80 };
    in(self, 4) = second;
    in(self, 0) = table;
    in<Block>(self, 8) = *name;
    (*name)->holders++;
    in(self, 0xc) = AT_ONCE;
    in<void *>(self, 0x10) = several(AT_ONCE);
    in(self, 0x14) = 0;
    {
        const Bytes path(*name);
        tell(0x496610, singleton(0x496040), self + 0x18, &path);
    }
    const Bytes path(*name);
    of(0xbdae70, self, &path);
    return self;
}
uint8_t *__thiscall animal_file_read_begun(uint8_t *self, const Block *name) {
    g_repeats_zzzza++;
    return file_read_begun(self, name, 0xf990b8, 0xf990c8);
}

// ---- 0x87f7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall shape_file_read_begun(uint8_t *self, const Block *name) {
    g_repeats_zzzza++;
    return file_read_begun(self, name, 0xf78f88, 0xf78f98);
}

// ---- 0x774060 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall any_that_wait(uint8_t *self) {   // one of the group's, of those that do
    g_repeats_zzzza++;
    enum : uint32_t { STANDS = 0x10, WAITS = 6 };
    const Holders all = members(self);
    const auto one = [&all](int32_t i) { return part_of(all[i], MEMBER); };
    const auto does_wait = [](uint8_t *who) { return state(who) == STANDS && step(who) == WAITS; };
    int32_t many = 0;
    for (int32_t i = 0; i < all.size(); i++) many += does_wait(one(i));
    if (many <= 0) return nullptr;
    int32_t left = any_number() % many;
    for (int32_t i = 0; i < all.size(); i++) {
        uint8_t *const who = one(i);
        if (does_wait(who) && !left--) return who;
    }
    return nullptr;
}

// ---- 0x736860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall path_end_ended(uint8_t *self) {   // (with what was shown there, and all that were beside it)
    g_repeats_zzzza++;
    static const uint32_t TABLES[][2] = {{0, 0xf6aa2c}, {4, 0xf6aa28}, {0x88, 0xf6aa20}};
    tables_set(self, TABLES);
    const auto shown = [self] { return other<DISPLAY>(self, 0xa8); };
    if (shown()) {
        if (void *const light = in<void *>(self, 0xc4)) {
            of(0x86a0d0, light);
            memory_free(light);
        }
        of(0x880f60, shown());
        refers_to_none(self + 0xa8);
    }
    unlink((Node *)(self + 0x78));
    in(self, 0x78) = in(self, 0x7c) = 0;
    while (in<Node *>(self, 0x44)->next) of(0x72d2d0, (void *)in<Node *>(self, 0x44)->value);
    reference_gone(self, 0xa8);
    reference_gone(self, 0x90);
    of(0xcd2b50, self + 0x88);
    of(0x736510, self);
}

// ---- 0x98b850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall show_effect_begun(uint8_t *self) {   // light, water or fire
    g_repeats_zzzza++;
    enum : uint32_t { LASER = 0x13ce628 };
    const auto begun = [](uint32_t by, void *made) { return ((void *(__fastcall *)(void *, uint8_t))by)(made, 0); };
    if (void *const laser = in<void *>(self, 0x50)) {
        void *const room = memory(0xc0);
        return begun(0xaf6050, room ? tell<void *>(0xaf6480, room, other<LASER>(laser, 0xbc)) : nullptr);
    }
    if (in(self, 0x4c)) {
        void *const room = memory(0xf0);
        return begun(0xadfed0, room ? tell<void *>(0xad95a0, room, of(0xadb340, in<void *>(self, 0x4c))) : nullptr);
    }
    if (!in(self, 0x48)) return nullptr;
    void *const made = room_with_nothing(0xf0, 0x9d50c0);
    tell(0x9d58d0, made, in(self, 0x48));
    return made;
}

// ---- 0x4823c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall solid_drawing_set(const uint8_t *self) {   // with a colour alone, or as it was
    g_repeats_zzzza++;
    enum : uint32_t { DRAWS = 0x13d0db8, WITH = 0x13d0e34, AS_IT_WAS = 0x12f958c, SHADES = 0xb0, SHADES_AGAIN = 0xac };
    if (!(*self & 1)) {
        ask(at<void *>(DRAWS), SHADES_AGAIN, at(AS_IT_WAS), at(WITH));
        return;
    }
    const Text name(made_by(0xbcfb10, "DrawSolidColourNoZ"));
    void *const draws = at<void *>(DRAWS);
    const uint32_t with = at(WITH);
    ask(draws, SHADES, tell(0xbdf160, at<void *>(0x13d0e04), &name), with);
}

// ---- 0x840900 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall scenery_begun(uint8_t *self, uint8_t *maker) {   // all that is in the park, before there is any
    g_repeats_zzzza++;
    enum : uint32_t { CLASS = 0x130bb28, HALF_ROUND = 0xb4 };
    static const uint32_t TABLES[][2] = {{0, 0xf77678}, {8, 0xf77670}, {0x30, 0xf77668}, {0x3c, 0xf7765c}, {0x44, 0xf77658}};
    static const uint32_t HEARS[][2] = {{0x1400128, 0x30}, {0x1339fc4, 0x3c}};
    const int32_t from[2] = {0, 0}, to[2] = {-1, -1};
    tell(0x488290, self + 8, 0x10u, self + 0x6c, from, to);
    tell(0xcd2b30, self + 0x30, at(0x10ec9f0));
    of(0x8fb150, self + 0x3c);
    of(0x441030, self + 0x44);
    tables_set(self, TABLES);
    nothing_at(self, 0x54, 0x68);
    nothing_at(self, 0xc4, 0xd0);
    self[0xd4] = 0;
    nothing_at(self, 0xd8, 0xdc);
    in_place::reference_null((uint32_t *)(self + 0xe0));
    self[0xf4] = 0;
    in_place::reference_null((uint32_t *)(self + 0xf8));
    nothing_at(self, 0x10c, 0x114);
    in(self, 0x118) = ~0u;
    in<float>(self, 0x11c) = in<float>(self, 0x120) = 1;
    nothing_at(self, 0x124, 0x128);
    in(self, 0x12c) = HALF_ROUND;
    self[0x130] = 0;
    const bool is_own = !maker;
    if (is_own) maker = at<uint8_t *>(CLASS);
    if (!maker[4])
        for (const auto &one : HEARS) {
            uint32_t event[5];
            tell(0xbecc10, maker, tell(0xbeca40, event, one[0], one[1]));
            of(0xbec5e0, event);
        }
    if (is_own) at<uint8_t *>(CLASS)[4] = 1;
    return self;
}

// ---- 0xa98c60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot {   // a place at one side of a pool's tile
    uint32_t words[9];
    Spot(void *tile, uint32_t side) { tell(0xac6810, this, tile, side); }
    Spot(const Spot &) = delete;
    ~Spot() {
        words[0] = 0xf70de0;
        of(0x40f730, words + 1);
    }
};
void *__fastcall way_over_edge(uint8_t *self) {   // from a pool's tile to the one that its edge is towards
    g_repeats_zzzza++;
    enum : uint32_t { POOLS = 0x13cdfe4, MIDDLE = 4, MOST = 100 };
    enum : int32_t { DRY = -2 };
    const auto tile = [self] { return of<uint8_t *>(0xa97710, self); };
    int32_t x = in<int32_t>(tile(), 0x128), y = in<int32_t>(tile(), 0x12c);
    uint32_t from = MIDDLE, to = MIDDLE;
    switch (in(self, 0x7c)) {
    case 4: x--, from = 3, to = 5; break;
    case 2: y--, from = 7, to = 1; break;
    case 1: x++, from = 5, to = 3; break;
    case 8: y++, from = 1, to = 7; break;
    }
    void *const beside = tell<void *>(0xa9f110, at<void *>(POOLS), x, y, in(tile(), 0x134));
    if (!beside || tell<int32_t>(0xaba650, beside, (uint32_t)MIDDLE) != DRY) return nullptr;
    const Spot begins(tile(), from), over(beside, to), ends(beside, MIDDLE);
    struct { uint32_t table = 0xf71bf8; uint8_t is_begun = 0; int32_t slot = -1; uint8_t is_done = 0; uint32_t most = MOST, unknown, looked_at = 0; float least = 0.01f; } plan;
    void *const way = tell<void *>(0xaabc60, &plan, &ends, 0u);
    if (way) {
        tell(0xac6d70, way, &over);
        tell(0xac6d70, way, &begins);
    }
    return way;
}

// ---- 0x56a2e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { GOES_ON = 0xd, DOES = 0x34 };
bool first_car_gone(uint8_t *self, void *car) {
    if (other<CAR>(self, 0x23c) != car) return false;
    kept_anew(self + 0x23c, 0xf36f64, nullptr, 0x510800);
    return true;
}
uint8_t __thiscall car_off_lift(uint8_t *self, void *car, uint32_t) {
    g_repeats_zzzza++;
    enum : uint32_t { IS_LIFTED = 0x38 };
    if (!first_car_gone(self, car)) return 0;
    if (in(self, 0x60) == IS_LIFTED) ask(self, DOES, (uint32_t)GOES_ON);
    return 1;
}

// ---- 0x56a1b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_off_brakes(uint8_t *self, void *car) {
    g_repeats_zzzza++;
    enum : uint32_t { STOPS = 8, STANDS = 5, IS_HELD = 0x11, IS_LET_GO = 0x10 };
    if (!first_car_gone(self, car)) return;
    const uint32_t did = in(self, 0x60);
    ask(self, DOES, did == STOPS ? (uint32_t)STANDS : did == IS_HELD ? (uint32_t)IS_LET_GO : (uint32_t)GOES_ON);
}

// ---- 0x8b5cc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall head_turned(uint32_t bone, uint8_t *self, float *rows, uint32_t) {   // the bones that look at something, as they are shown
    g_repeats_zzzza++;
    constexpr float HALF_TURN = 3.1415927410125732f;
    if (!self) return;
    const auto set = [rows](const Round &as) {
        as.to(rows);
        rows[3] = rows[7] = rows[11] = 0;
        rows[15] = 1;
    };
    if (bone == in(self, 0x104)) {
        Round as(rows);
        as.squared();
        as.turned(ABOUT_SIDE, in<float>(self, 0xac));
        set(as);
    } else if (bone == in(self, 0x100)) {
        Round as;
        alignas(16) const Way up = UP;
        tell(0xbedac0, &as, self + 0xb0, &up);
        as.turned(ABOUT_UP, (float)((Exact)in<float>(self, 0xa8) - HALF_TURN));
        set(as);
    }
}

// ---- 0x9f6c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_seen_from(uint8_t *self, const void *where, const void *ahead) {   // where the camera of a flight is to be
    g_repeats_zzzza++;
    enum : uint32_t { VIEW = 0xe0, SCREEN = 0x1103b6c, CAMERAS = 0x13429a8, MOVED_AND_TURNED = 3, NARROW = 0x3ec90fdb };
    constexpr float WHOLE = 255, FURTHER = 10;
    uint8_t *const view = self + VIEW;
    in(self, 0xd8) = (uint32_t)whole(((Exact)1 - in<float>(at<void *>(SCREEN), 0x180)) * WHOLE) << 24;
    const auto changed = [view] { in<uint16_t>(view, 0x1a4) |= MOVED_AND_TURNED; };
    const auto now = [] {   // (the view that is shown)
        uint8_t *const all = at(CAMERAS) ? at<uint8_t *>(CAMERAS) : singleton<uint8_t *>(0xa63450);
        uint8_t *const shown = in<uint8_t *>(all, 0x48);
        return shown ? shown : all + 0x200;
    };
    changed();
    in(view, 0x190) = NARROW;
    in(view, 0x188) = in(now(), 0x188);
    in<float>(view, 0x18c) = (float)((Exact)in<float>(now(), 0x188) + FURTHER);
    in<float>(view, 0x194) = 1;
    tell(0xcd6850, view, now());
    put_at(view + 0x160, where);
    if (view[0x1a7]) changed();
    else view[0x1a4] |= 2;
    alignas(16) const Way up = UP;
    tell(0xbedac0, view + 0x120, ahead, &up);
    in(view, 0x150) = 0;
    marked_changed(view, 1);
}

// ---- 0x7cf350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sweeper_goes_on(uint8_t *self) {   // from what has been done to what is next
    g_repeats_zzzza++;
    enum : uint32_t { SWEPT = 0x12f51b4, DOES_WITH = 0x140, WHERE = 0x64, ROWS = 0x40 };
    enum : int32_t { NOTHING = -1 };
    int32_t &does = in<int32_t>(self, 0x194), &wants = in<int32_t>(self, 0x308);
    if (does == NOTHING) return;
    void *const what = part_of(self + 0x1c0, SWEPT);
    const auto with = [self, what](uint32_t how) { ask(self, DOES_WITH, what, how); };
    const auto with_it = [&](uint32_t how) { if (what) with(how); };
    const auto as_wanted = [&] {
        switch (wants) {
        case 0:
            if (does) with_it(1);
            does = 0;
            break;
        case 1: does = 1; break;
        case 2: does = 4; break;
        case 3:
            if (does != 7) with_it(3);
            does = 7;
            break;
        case 4: does = 10; break;
        case 5: does = 11; break;
        case 6: does = 12; break;
        case 7: does = 13; break;
        case 8: does = 14; break;
        case 10: does = 16; break;
        }
    };
    switch (does) {
    case 0: case 3: case 6: case 7: case 11: as_wanted(); break;
    case 1: does = 2, with_it(4); break;
    case 2: if (wants != 1) does = 3; break;
    case 4: does = 5, with_it(2); break;
    case 5: if (wants != 2) does = 6; break;
    case 8:
        if (!wants) with(1), does = 9;
        else if (wants == 6) does = 12;
        break;
    case 9: case 12: case 16: does = 0; break;
    case 10: does = 8; break;
    case 13: case 14: does = 15, wants = 9; return;
    }
    const auto shown = [self] { return of<uint8_t *>(0x7cae40, self); };
    if (shown()) {
        ask(shown(), WHERE);
        const uint32_t *const rows = (const uint32_t *)(shown() + 0x70);
        for (uint32_t i = 0; i < ROWS / 4; i++) in(self, 0x50 + i * 4) = rows[i];
    }
    of(0x7cab60, self);
}

// ---- 0x821020 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall tile_beside_found(uint8_t *self, int32_t from, int32_t towards, uint8_t *to, uint8_t is_last) {   // or the one beside that, around the corner
    g_repeats_zzzza++;
    enum : int32_t { SIDES = 4 };
    const auto is_itself = [&](int32_t side) {
        in(to, 0x1c) = side;
        kept_anew(to, SIDE_CLASS, self, SIDE_KEPT);
        return 1;
    };
    if (from == towards) return is_itself((from + 1) % SIDES);
    if (towards == (from + 1) % SIDES) return is_itself((from + 3) % SIDES);
    void *const beside = other<TILE>(self, 0x6c + towards * 0x1c);
    if (!beside) return 0;
    if (!is_last) return tell<uint8_t>(0x821020, beside, from, (towards + 2) % SIDES, to, 1u);
    {
        Lent its;
        tell(0x815910, &its, beside);
        tell(SIDE_KEPT, to, &its);
    }
    in(to, 0x1c) = from;
    return 1;
}

// ---- 0xb8d9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall mate_looked_for(uint8_t *self) {   // when there is another of its kind behind the same fence
    g_repeats_zzzza++;
    enum : uint32_t { FAMILY = 0x13d0188, FENCE_SIZE = 0xb8, ANIMALS = 0x20 };
    struct Kind { void *its; int32_t many; };
    const auto has_none = [self] {
        if (!of<uint8_t>(0xb89570, other<FAMILY>(self, 0xe0))) return false;
        const uint32_t fence = in(self, 0x180);
        uint8_t *const all = in<uint8_t *>(singleton(0x491140), 0x74) + fence * FENCE_SIZE + ANIMALS;
        if (!all) return false;
        int32_t many = 0;
        for (int32_t i = 0; i < in<int32_t>(all, 0x38); i++) {
            const Kind &one = in<const Kind *>(all, 0x34)[i];
            const auto is_same_kind = [&] {
                Text name, own;
                const void *const its = tell<const void *>(0xb0abc0, one.its, &name);
                return !tell(0xbce970, tell<void *>(0xb870a0, self, &own), its);
            };
            if (is_same_kind()) many += one.many;
        }
        return !many;
    };
    if (has_none()) {
        refers_to_none(self + 0x190);
        in(self, 0x68) = 0;
        self[0x70] = 0;
        return;
    }
    tell(0xb8a850, self, 0u);
    self[0x70] = 1;
}

// ---- 0x778b00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall group_looks_for_pool(uint8_t *self) {   // near the first of them
    g_repeats_zzzza++;
    enum : uint32_t { GOES = 0xc, LOOKS = 4 };
    const uint8_t *const first = in(self, 0x48) ? part_of(self + 0x50, MEMBER) : nullptr;
    Bits where;
    put_at(&where, first + 0x80);
    void *const found = tell<void *>(0x81d370, &where, 32.0f, 1.0f);
    if (!found) return 0;
    in(self, 0x7c) = GOES;
    in(self, 0x80) = LOOKS;
    forget(self + 0x84);
    uint8_t *const its = in<uint8_t *>(self, 0x50);
    in(its, 8)++;
    refer(self + 0x84, its);
    refers_to(self + 0x98, found);
    in(self, 0xac) = ~0u;
    return 1;
}

// ---- 0xa29e80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall item_taken_from(uint8_t *self, uint8_t *stall, uint8_t *as) {   // something bought: what it is called, how good it is, its colours
    g_repeats_zzzza++;
    enum : uint32_t { HOLDER = 0x1342768, OWN_COLOUR = 0x40000 };
    const auto kind = [self] { return in<void *>(self, 0xa0); };
    refers_to(self + 0x44, in<void *>(in<void *>(stall, 0x9c), 0x6c));
    made_known(self);
    if (in(kind(), 0x24)) {
        if (as) tell(0x46d1b0, self + 0x68, as + 0x68);
        else {
            void *const made = room_with_nothing(0xb0, 0xa29230);
            {
                Lent its;
                tell(0x46d9d0, &its, made);
                tell(0x46d1b0, self + 0x68, &its);
            }
            const uint32_t holds = in(kind(), 0x24);
            tell(0xa297d0, other<HOLDER>(self, 0x68), holds, 0u);
        }
    }
    {
        Text name;
        text_shared(in<Block>(self, 0x64), *tell<const Block *>(0x591170, stall, &name));
    }
    in<float>(self, 0x58) = (float)of<Exact>(0xa32200, stall);
    in<float>(self, 0x5c) = (float)of<Exact>(0xa32320, stall);
    in<float>(self, 0x60) = (float)of<Exact>(0xa32440, stall);
    for (uint32_t i = 0; i < 4; i++) self[0x98 + i] = in(self, 0xa8) != ~0u && in(kind(), 0x28) & OWN_COLOUR ? self[0xa8] : stall[0x68 + i];
}

// ---- 0x7efce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall uniforms_begun(uint8_t *self, uint8_t *maker, uint32_t second, uint32_t third) {   // what those who work here wear
    g_repeats_zzzza++;
    enum : uint32_t { CLASS = 0x130ab18, FIELDS = 0x130ac18, FILES = 0x130aae0, NOW = 0x130aad8 };
    static const struct { const char *name; uint32_t kept; } ALL[] = {{"HandymanUpper", 0x130aa18}, {"HandymanLower", 0x130a8d8}, {"MechanicUpper", 0x130a918}, {"MechanicLower", 0x130a958},
        {"SecurityGuardUpper", 0x130a9d8}, {"SecurityGuardLower", 0x130a998}, {"Vendor", 0x130aa98}, {"AnimalKeeperUpper", 0x130aa58}};
    tell(0x800a80, self, maker ? maker : at<uint8_t *>(CLASS), second, third);
    in(self, 0) = 0xf742ac;
    in(self, 4) = 0xf742a8;
    in<Block>(self, 0x40) = wide_text("StaffUniforms\\Standard");
    const bool is_own = !maker;
    if (is_own) maker = at<uint8_t *>(CLASS);
    if (!maker[4])
        if (uint8_t *const fields = part_in(maker, FIELDS)) {
            void *const room = memory(0x2c);
            if (room) {
                tell(0x8088c0, room, "costumeOverlayName", "string", 0u, 0x40u);
                in(room, 0) = 0xf29780;
            }
            tell(0x8087e0, fields + 0x1c, room);
        }
    if (is_own) at<uint8_t *>(CLASS)[4] = 1;
    files_held();
    {
        Text whole;
        const Bytes path(*tell<const Block *>(0x403be0, self + 0x40, &whole, "\\Uniforms"));
        read_from_file((void *)FILES, 0xbd9f00, &path);
    }
    read_into((void *)FILES, 1, (const void *)0x1303cfc);
    read_from((void *)FILES, 2, 0x13d0e0c);
    files_let_go();
    for (const auto &one : ALL) tell(0x7efc60, self, one.kept, one.name);
    at<void *>(NOW) = self;
    return self;
}

// ---- 0xb415f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall animal_made(uint8_t *kind, uint32_t age, uint8_t has_values, uint8_t is_wild, uint8_t is_shown) {
    g_repeats_zzzza++;
    enum : uint32_t { YOUNG = 0, NEWEST = 2, NEWER = 3, WILD = 10, TAME = 2, CLOCK = 0x1106c54, A_DAY = 0x168 };
    uint8_t *const made = (uint8_t *)room_with_nothing(0x268, 0xb40000);
    kept_anew(made + 0x40, 0xf96b08, kind, 0xb368d0);
    in(made, 0xa4) = age;
    in(made, 0xa8) = TAME;
    if (is_wild) in(made, 0xa8) = WILD;
    void *const values = in<void *>(in<void *>(kind, 0x54), 0x28);
    if (has_values) {
        const auto about = [values](uint32_t which) { return ((uint32_t(__fastcall *)(uint32_t))0xb34740)(in(values, which)); };   // (no two are quite the same)
        in(made, 0xec) = about(0x14);
        for (uint32_t i = 0; i < 16; i += 4) in(made, 0xd8 + i) = about(i);
        in(made, 0xe8) = ((uint32_t(__fastcall *)(uint32_t))0xb346b0)(in(values, 0x10));
        kept_anew(made + 0x114, 0xf992f0, of<void *>(0xb556f0, made), 0xb36950);
    }
    in(made, 0x16c) = in(at(CLOCK) ? at<void *>(CLOCK) : singleton(0x444090), 0x48);
    const bool is_new = age == NEWEST || age == NEWER;
    if (!is_new) {
        const int32_t since = in(made, 0xe8) * A_DAY;
        in<float>(made, 0x16c) = (float)((Exact)in<float>(made, 0x16c) - since);
    }
    made[0xfc] = !is_new;
    if (in<uint8_t>(the_park_itself(), 0x18a)) made[0xfe] = 1;
    of(0xb39260, made);
    made[0xfd] = age == YOUNG || age == NEWEST;
    if (is_shown) made_known(made);
    return made;
}

// ---- 0xc9c210 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shadow_shaders_found(uint8_t *self, void *all) {
    g_repeats_zzzza++;
    const auto found = [all](const char *name) {
        const Text its(made_by(0xbcfb10, name));
        return tell<void *>(0xbdf180, all, &its);
    };
    in<void *>(self, 0x70) = found("GE_Shadows_ShadowProject");
    in<void *>(self, 0x74) = found("GE_Shadows_DebugShadowBuffer");
}

// ---- 0x9b37b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall show_values_edited(uint8_t *self, uint8_t *what) {   // (or nothing's)
    g_repeats_zzzza++;
    in<void *>(self, 0xd4) = what;
    const auto value = [self](uint32_t offset) {
        uint8_t *const its = in<uint8_t *>(self, 0xd4);
        return its ? its + offset : nullptr;
    };
    for (uint32_t i = 0; i < 24; i += 4) tell(0x6a8300, in<void *>(self, 0xd8 + i), value(0x88 + i));
    tell(0x6abd60, in<void *>(self, 0x108), value(0x84), 1u);
}

// ---- 0x456200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall friends_read(const Block *folder) {
    g_repeats_zzzza++;
    enum : uint32_t { FRIENDS = 0x1106db4 };
    const auto its_path = [folder] {
        Text whole;
        const Text name(wide_text("RCT3.fc"));
        Text start;
        slashed_path(name, folder, start, whole);
        return whole.handed_over();
    };
    const Text path(its_path());
    const auto is_there = [&path] {
        const Bytes its(path.block);
        return of<uint8_t>(0xbe45e0, (void *)&its) != 0;
    };
    uint8_t *const saved = is_there() ? (uint8_t *)part_or_none(Loaded(&path).object(), FRIENDS) : nullptr;
    if (!saved) return nullptr;
    void *const room = memory(0x10);
    void *const made = room ? tell<void *>(0x455fd0, room, saved + 0x40) : nullptr;
    deleted(saved);
    return made;
}

// ---- 0x7897e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall visitor_page_shown(uint8_t *self, uint32_t which) {   // who it is, and what they do or think most of all
    g_repeats_zzzza++;
    enum : uint32_t { DOES = 0, THINKS = 1, SAYS_WHAT_IT_DOES = 0x90 };
    struct Thought { uint32_t what, detail; float how_much; uint32_t unknownc; uint8_t *about; uint32_t unknown14[8]; };
    static_assert(sizeof(Thought) == 0x34);
    uint8_t *const who = part_of(self + 0xdc, MEMBER);
    if (!who) return;
    const auto shown = [self](uint32_t line, const void *words) { tell(0x41bea0, in<void *>(self, line), words); };
    {
        Text name;
        shown(0xec, tell<const void *>(0x7c8700, who, &name));
    }
    if (which == DOES) {
        Text does;
        shown(0xf0, ask<const void *>(who, SAYS_WHAT_IT_DOES, &does));
    }
    if (which != THINKS) return;
    const Thought *most = nullptr;
    float how_much = 0;
    for (int32_t i = 0; i < in<int32_t>(who, 0x27c); i++) {
        const Thought &one = in<const Thought *>(who, 0x278)[i];
        if (!(how_much < one.how_much) || !one.what) continue;
        most = &one;
        how_much = one.how_much;
    }
    if (!most) {
        tell(0x4d7e70, in<void *>(self, 0xf0), "");
        return;
    }
    struct Told { const Thought *what; void *who; } told = {most, who};
    const auto thought = [&](Text &to) { return call_in_place_fast(0x49bd10, (uint32_t)(uintptr_t)&to, most->what, 0x30, [](uint8_t *area, void *context) {
        const Told &its = *(const Told *)context;
        in(area, 0x2c) = in((void *)its.what, 8);
        in_place::reference_to((uint32_t *)(area + 0x18), its.who);
        in(area, 4) = 0xf26ae0;
        in<void *>(area, 0x14) = area + 4;
        in(its.what->about, 8)++;
        uint8_t *const handle = its.what->about;
        in<void *>(area, 8) = handle;
        Node *const link = (Node *)(area + 0xc), *const head = in<Node *>(handle, 0x20);
        link->next = head->next;
        head->next->prev = link;
        link->prev = head;
        head->next = link;
        in(area, 0) = its.what->detail;
    }, &told); };
    const auto quoted = [&thought] {
        Text its;
        const uint32_t said = thought(its);
        const Text mark(wide_text("\""));
        Text start, whole;
        return tell<Text *>(0x403be0, tell<void *>(0x403bb0, (void *)&mark, &start, said), &whole, "\"")->shared();
    };
    const Text its(quoted());
    shown(0xf0, &its);
}

// ---- 0xa29b60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall item_named(uint8_t *self, Block *to) {   // and where it is from, when that is said
    g_repeats_zzzza++;
    enum : uint32_t { SAYS_WHERE = 0x10, NAMED = 0x12f0020, NAME = 0 };
    Text says;
    tell(0xa290d0, self, &says);
    const auto also = [&says](const Block *name) {
        Text whole;
        joined_on(says.block, *((const Block *(__fastcall *)(Text *, const char *, const Block *))0x403ce0)(&whole, " : ", name));
    };
    const auto from = [self] { return in<void *>(in<void *>(self, 0x88), 0xc); };
    if (in(in<void *>(self, 0xa0), 0x28) & SAYS_WHERE && from()) {
        Text name;
        if (void *const its = part_in(from(), NAMED)) also(ask<const Block *>(its, NAME, &name));
        else if (from() == the_park_itself()) also(tell<const Block *>(0x707230, the_park_itself(), &name));
    }
    *to = says.shared();
    return to;
}

// ---- 0x989440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall effect_moved(uint8_t *self, void *to) {   // to where the thing that it is on has it
    g_repeats_zzzza++;
    enum : uint32_t { FIRE = 0x48, LASER = 0x4c, WATER = 0x50, PLACE = 0x60 };
    if (!object_of(self)) return 0;
    alignas(16) uint32_t rows[16];
    tell(0x82d7f0, in<void *>(self, 0x44), rows, in(self, 0x14), 1u);
    alignas(16) uint32_t where[4];
    put_at(where, rows + 12);
    if (to) put_at(to, rows + 12);
    const auto turned = [&](uint32_t which, uint32_t by) {
        Round as(rows);
        as.squared();
        tell(by, in<void *>(self, which), &as);
        return 1;
    };
    if (in(self, FIRE)) {
        tell(0x9d4fc0, in<void *>(self, FIRE), where);
        return turned(FIRE, 0x9d5040);
    }
    for (const uint32_t which : (const uint32_t[]){LASER, WATER})
        if (uint8_t *const effect = in<uint8_t *>(self, which)) {
            put_at(effect + PLACE, where);
            return turned(which, which == LASER ? 0x9885e0 : 0x988500);
        }
    return 0;
}

// ---- 0x4f0f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_marker_moved(uint8_t *self) {   // above what is being placed, or gone when nothing is
    g_repeats_zzzza++;
    enum : uint32_t { MARKERS = 0x1106cf8, PLACES = 1, PLACES_AGAIN = 3 };
    int32_t &marker = in<int32_t>(self, 0x7f8);
    if (marker == -1) return;
    const uint32_t does = in(self, 0x144);
    const auto markers = [] { return at<uint8_t *>(MARKERS); };
    if (does != PLACES && does != PLACES_AGAIN) {
        tell(0x44a690, markers(), marker);
        marker = -1;
        return;
    }
    const auto placed = [self] { return in<void *>(in<void *>(self, 0x65c), 0x34); };
    if (!in(self, 0x65c)) return;
    uint8_t *const what = other<ATTRACTION>(placed(), 0x54);
    if (!what) return;
    alignas(16) float where[4];
    uint32_t turned;
    tell(0x84a3a0, placed(), where, &turned);
    const float height = (float)((Exact)in<float>(what, 0x124) + in<float>(self, 0x7f4));
    tell(0x4499c0, markers(), marker, turned);
    tell(0x4499e0, markers(), marker, (uint32_t)markers()[0x34]);
    tell(0x44b2a0, markers(), marker, height, where);
}

// ---- 0xb47380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall task_given(uint8_t *self, void *task) {   // after all it has, or as the next when the last may not be followed
    g_repeats_zzzza++;
    enum : uint32_t { TASK = 0x13d0058, IS_FOR_ALL = 0x13d0120, EACH = 0x1c, NEXT = 0x84, KEEPS = 0xb37d60, WHO = 0x28 };
    if (self[0xad] && !part_or_none(task, IS_FOR_ALL)) return 0;
    int32_t &last = in<int32_t>(self, 0x78);
    const auto place = [self](int32_t i) { return in<uint8_t *>(self, 0x7c) + i * EACH; };
    if (last > -1) {
        if (in<int32_t>(self, 0x80) <= last + 1) tell(0xb46850, self + 0x7c, last + 3);
        if (!of<uint8_t>(0xb7a480, other<TASK>(place(last), 0))) {
            if (void *const was = other<TASK>(self, NEXT)) {
                of(0xb7a440, was);
                refers_to_none(self + NEXT);
            }
            Lent its;
            tell(0xb3a6d0, &its, task);
            tell(KEEPS, self + NEXT, &its);
            return 1;
        }
    }
    last++;
    kept_anew(place(last), 0xf992ec, task, KEEPS);
    tell(0xb7aa10, task, ask(self, WHO));
    return 1;
}

// ---- 0x4f0c70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_button_set(uint8_t *self, uint32_t which, int32_t how) {   // as it may be used, or not, or is
    g_repeats_zzzza++;
    enum : uint32_t { PICTURES = 0x10ee328, IS_OFF = 0x400000, FIRST_KIND = 0xe, LAST_KIND = 0x12 };
    enum : int32_t { MAY_BE = 0, MAY_NOT = 1, IS_IT = 2 };
    uint8_t *const button = in<uint8_t *>(self, 0x748 + which * 4);
    void *const kept = &at(PICTURES + which * 8);
    uint32_t &flags = in(button, 0x94);
    const auto is_shown = [button](uint32_t is) { tell(0x67a7a0, button, is); };
    const auto pictured = [button, kept](uint32_t by) {
        Asset its;
        tell(0x67b4b0, button, tell<const void *>(by, kept, &its), 0u);
    };
    const auto has = [kept](uint32_t by) {
        Asset its;
        return tell<uint8_t>(0xbd1420, tell<void *>(by, kept, &its), 0u) != 0;
    };
    const auto is_on = [&](uint32_t by) {
        pictured(by);
        flags &= ~IS_OFF;
        is_shown(1);
    };
    switch (how) {
    case MAY_BE: is_on(0x4f06b0); break;
    case MAY_NOT:
        if (has(0x4f07f0)) is_on(0x4f07f0);
        else {
            flags |= IS_OFF;
            is_shown(0);
        }
        break;
    case IS_IT:
        if (has(0x4f0930)) {
            pictured(0x4f0930);
            is_shown(1);
        } else is_shown(0);
        flags |= IS_OFF;
        break;
    }
    if (which < FIRST_KIND || which > LAST_KIND) return;
    if (how == MAY_BE || how == MAY_NOT) of(0x6afc20, button);
    else if (how == IS_IT) of(0x6b0990, button);
}

// ---- 0x533ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall queue_sign_found(uint8_t *self, uint8_t *piece) {   // (a piece of scenery that its maker says is one)
    g_repeats_zzzza++;
    enum : uint32_t { SCENERY = 0x20, FIELD = 0x1310fd8 };
    struct Said { const char *name, *what; };
    struct Words {
        Text all;
        explicit Words(const Text &from) { tell(0x834180, this, &from); }
        ~Words() { (void)all.handed_over(), of(0x533d90, this); }
    };
    if (in(piece, 0xc0) != in(self, 4)) return;
    void *const kind = in<void *>(piece, 0xcc);
    if (in(kind, 0x48) != SCENERY) return;
    for (int32_t i = 0; i < in<int32_t>(kind, 0x68); i++) {
        const auto said = [kind, i]() -> const Said & { return in<const Said *>(kind, 0x6c)[i]; };
        const auto is_field = [said] {
            Text field;
            void *const its = tell<void *>(0x46d630, (void *)FIELD, &field);
            const Text name(wide_or_none(said().name));
            return !tell(0xbce970, its, &name);
        };
        if (!is_field()) continue;
        const auto all_words = [said] { return wide_or_none(said().what); };
        struct From { Text text; Words words; explicit From(Block its) : text(its), words(text) { let_go(text.handed_over()); } } from(all_words());
        Text word(no_wide_text());
        while (!tell(0x834540, &from.words, &word)) {
            const auto is_sign = [&word] {
                const Text sign(wide_text("queuesign"));
                return is_same(word, sign);
            };
            if (!is_sign()) continue;
            in<void *>(self, 8) = piece;
            break;
        }
    }
}

// ---- 0x686550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall design_name_shown(uint8_t *self, uint32_t) {   // (nothing may be done with one that has none)
    g_repeats_zzzza++;
    enum : uint32_t { NOT_NAMED = 0x12fe69c };
    {
        Text name;
        text_shared(in<Block>(self, 0x584), *tell<const Block *>(0x53b850, self + 0x104, &name));
    }
    const Text words(wide_or_none(at<const uint16_t *>(NOT_NAMED)));
    const auto is_named = [&] {
        Text start, none;
        void *const its = ((void *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&start, "<", &words);
        return tell(0xbce970, self + 0x584, tell<const void *>(0x403be0, its, &none, ">")) != 0;
    };
    if (!is_named()) return;
    of(0x6afc20, in<void *>(self, 0x580));
    of(0x6b0740, in<void *>(self, 0x580));
}

// ---- 0xc6af40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void debug_box_begun(void *box, const void *name, uint32_t kind, uint32_t table) {
    tell(0xc65f20, box, name, kind);
    list_begun((uint8_t *)box + 0xb0);
    in<float>(box, 0xc8) = 0.04f;
    in(box, 0) = table;
    in(box, 0xd0) = 0;
}
uint8_t *__thiscall debug_window_begun(uint8_t *self, const void *name, uint8_t may_scroll, uint32_t kind) {   // a row for its title and what is in it
    g_repeats_zzzza++;
    enum : uint32_t { TITLE_ROW = 0x84, ROWS = 0x80, SCROLLS = 0x8190, LIGHT_GREY = 0xffb0b0b0 };
    const auto holds = [self](void *what) { tell(0xc69f00, self, what); };
    debug_box_begun(self, name, kind, 0xfb8880);
    void *&rows = in<void *>(self, 0xe4);
    if (void *const room = memory(0xe0)) {
        const Unnamed none;
        in<void *>(self, 0xe0) = tell<void *>(0xc69f90, room, &none, (uint32_t)TITLE_ROW, 0u);
        holds(in<void *>(self, 0xe0));
    } else {
        in(self, 0xe0) = 0;
        holds(nullptr);
    }
    if (void *const room = memory(0xe0)) {
        const Unnamed none;
        debug_box_begun(room, &none, may_scroll ? (uint32_t)ROWS : 0u, 0xfb82a8);
        rows = room;
    } else rows = nullptr;
    if (!may_scroll) holds(rows);
    else if (void *const room = memory(0xf0)) {
        const Unnamed none;
        holds(tell<void *>(0xc69ab0, room, &none, rows, (uint32_t)SCROLLS, 0u, 0.016f, (uint32_t)LIGHT_GREY));
    } else holds(nullptr);
    return self;
}

// ---- 0x86ebb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall any_to_buy(uint8_t *self) {   // of what is in a group, or in those in it
    g_repeats_zzzza++;
    enum : uint32_t { SHOPS = 0x12f57d0 };
    const auto shop = [] { return at(SHOPS) ? at<void *>(SHOPS) : singleton(0x620d30); };
    for (const Node *one = in<const Node *>(self, 0x130); one && one->next; one = one->next) {
        void *const item = (void *)one->value;
        Text name(no_wide_text());
        tell(0x836aa0, item, &name);
        if (tell<uint8_t>(0x620c20, shop(), &name) && (!in<uint8_t>(shop(), 4) || in(item, 0x198))) return 1;
    }
    for (const Node *one = in<const Node *>(self, 0x148); one->next; one = one->next)
        if (of<uint8_t>(0x86ebb0, *(void **)one->value)) return 1;
    return 0;
}

// ---- 0xbe5220 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall file_copied(const char *from, const char *to) {   // (one at a time)
    g_repeats_zzzza++;
    enum : uint32_t { FILES = 0x13e33ac, LOCK = 0x10f2ce0 };
    struct Lock {
        struct Key { uint32_t first, second; };
        uint32_t its;
        Lock() {
            Key key;
            ((void(__fastcall *)(Key *, uint32_t))0xbcde60)(&key, LOCK);
            tell(0xbcdf40, &its, key);
        }
        ~Lock() { of(0xbcddf0, (void *)LOCK); }
    } const lock;
    const Text second(bytes_or_none(to)), first(bytes_or_none(from));
    return tell<uint8_t>(0xc17bb0, at<void *>(FILES), &first, &second);
}

// ---- 0x68c770 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_file_opened(uint8_t *self) {   // the one that is chosen, or the first in the folder
    g_repeats_zzzza++;
    const auto opened = [self](const void *folder, Text &whole) { tell(0x68be70, self, tell<const void *>(0x403bb0, (void *)folder, &whole, self + 0xe8)); };
    void *const chosen = in<void *>(self, 0xe4);
    Text folder;
    if (!chosen) {
        Text whole;
        opened(tell<const void *>(0x6879a0, in<void *>(self, 0xfc), &folder), whole);
        return;
    }
    tell(0x685ba0, chosen, &folder);
    {
        Text name;
        text_shared(in<Block>(self, 0xe8), *tell<const Block *>(0x685b70, in<void *>(self, 0xe4), &name));
    }
    Text whole;
    opened(&folder, whole);
}

// ---- 0xb9c5f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall broken_fences_fall(uint8_t *self) {   // (in a cloud of dust, and what is behind them is out)
    g_repeats_zzzza++;
    enum : uint32_t { FENCE_SIZE = 0xb8, AREA = 0x13d0634, IS_OPEN = 0x1c, IS_NEW = 2, STATE = 0x1c, IS_BROKEN = 4, PLACE = 0x90 };
    struct Post { uint32_t unknown[12]; void *shown; };
    struct Fenced { int32_t whose; uint32_t is_new; uint8_t sides[4]; Post **posts; uint32_t unknown[2]; };
    static_assert(sizeof(Fenced) == 0x18);
    for (int32_t x = 0; x < in<int32_t>(self, 0x64); x++)
        for (int32_t y = 0; y < in<int32_t>(self, 0x68); y++) {
            Fenced &square = in<Fenced *>(self, 0x6c)[in<int32_t>(self, 0x64) * y + x];
            if (square.whose < 0) continue;
            const auto fence = [self, &square] { return in<uint8_t *>(self, 0x74) + square.whose * FENCE_SIZE; };
            const auto is_broken = [&](uint32_t side) {
                other<FENCE>(fence(), 4);   // (looked up, and nothing more)
                return (square.sides[side] & STATE) == IS_BROKEN;
            };
            bool is_any = false;
            for (uint32_t side = 0; side < 4 && !is_any; side++) is_any = is_broken(side);
            if (!is_any) continue;
            square.is_new = IS_NEW;
            uint8_t *const area = other<AREA>(fence(), 0x5c);
            ask(area, IS_OPEN);
            in<float>(area, 0xa4) = 1;
            for (uint32_t side = 0; side < 4; side++) {
                if (!is_broken(side)) continue;
                Bits where;
                put_at(&where, (uint8_t *)square.posts[side]->shown + PLACE);
                tell(0x54f610, singleton(0x4779c0), &where);
            }
            tell(0xb98870, self, x, y, x, y);
        }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5359d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x8b, 0xd9, 0x83, 0x7b};
REWRITE("RepeatsZZZZA::MayQueue", 0x5359d0, first_0x5359d0, (&may_queue), &g_repeats_zzzza);
static const uint8_t first_0x8175a0[] = {0x6a, 0xff, 0x68, 0x00, 0xd6, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::WaterTileBegun", 0x8175a0, first_0x8175a0, (&water_tile_begun), &g_repeats_zzzza);
static const uint8_t first_0xcae420[] = {0x6a, 0xff, 0x68, 0xa9, 0x59, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::WholePath", 0xcae420, first_0xcae420, (&whole_path), &g_repeats_zzzza);
static const uint8_t first_0x9dbb10[] = {0x6a, 0xff, 0x68, 0x7e, 0x59, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ShotCostShown", 0x9dbb10, first_0x9dbb10, (&shot_cost_shown), &g_repeats_zzzza);
static const uint8_t first_0x741740[] = {0x53, 0x55, 0x56, 0x8b, 0xe9, 0x57, 0x33, 0xc9, 0xe8, 0x33, 0xfb, 0xff, 0xff, 0x8b};
REWRITE("RepeatsZZZZA::VetCalled", 0x741740, first_0x741740, (&vet_called), &g_repeats_zzzza);
static const uint8_t first_0x820740[] = {0x6a, 0xff, 0x68, 0x18, 0xe5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::TilesBesideFound", 0x820740, first_0x820740, (&tiles_beside_found), &g_repeats_zzzza);
static const uint8_t first_0xc66730[] = {0x6a, 0xff, 0x68, 0x89, 0x28, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::DebugValueDrawn", 0xc66730, first_0xc66730, (&debug_value_drawn), &g_repeats_zzzza);
static const uint8_t first_0xc33730[] = {0x6a, 0xff, 0x68, 0xc2, 0x03, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ValueLineBegun", 0xc33730, first_0xc33730, (&value_line_begun), &g_repeats_zzzza);
static const uint8_t first_0x77d970[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb3, 0x1a, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZA::GroupGoesNear", 0x77d970, first_0x77d970, (&group_goes_near), &g_repeats_zzzza);
static const uint8_t first_0x98bf10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0xd9, 0x05, 0xdc, 0x0c, 0x0f};
REWRITE("RepeatsZZZZA::ShotTurnedLeft", 0x98bf10, first_0x98bf10, (&shot_turned_left), &g_repeats_zzzza);
static const uint8_t first_0x98c090[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0xd9, 0x86};
REWRITE("RepeatsZZZZA::ShotTurnedRight", 0x98c090, first_0x98c090, (&shot_turned_right), &g_repeats_zzzza);
static const uint8_t first_0x4c8cc0[] = {0x6a, 0xff, 0x68, 0x8a, 0x36, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::RidePageEnded", 0x4c8cc0, first_0x4c8cc0, (&ride_page_ended), &g_repeats_zzzza);
static const uint8_t first_0xb04200[] = {0x6a, 0xff, 0x68, 0xfc, 0xec, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::DartCameraBegun", 0xb04200, first_0xb04200, (&dart_camera_begun), &g_repeats_zzzza);
static const uint8_t first_0xa4bb00[] = {0x6a, 0xff, 0x68, 0x98, 0xfd, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::SizeChosen", 0xa4bb00, first_0xa4bb00, (&size_chosen), &g_repeats_zzzza);
static const uint8_t first_0x682a20[] = {0x6a, 0xff, 0x68, 0xed, 0x9e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::DragEnded", 0x682a20, first_0x682a20, (&drag_ended), &g_repeats_zzzza);
static const uint8_t first_0xa03ef0[] = {0x6a, 0xff, 0x68, 0x00, 0x88, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ShowLoaded", 0xa03ef0, first_0xa03ef0, (&show_loaded), &g_repeats_zzzza);
static const uint8_t first_0x4659b0[] = {0x6a, 0xff, 0x68, 0x83, 0xc1, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::SearchBegun", 0x4659b0, first_0x4659b0, (&search_begun), &g_repeats_zzzza);
static const uint8_t first_0x523910[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x80, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZZA::ThrustersSet", 0x523910, first_0x523910, (&thrusters_set), &g_repeats_zzzza);
static const uint8_t first_0x4ce9b0[] = {0x6a, 0xff, 0x68, 0xd2, 0x3e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::SeatChoiceNamed", 0x4ce9b0, first_0x4ce9b0, (&seat_choice_named), &g_repeats_zzzza);
static const uint8_t first_0x811860[] = {0x6a, 0xff, 0x68, 0x8c, 0xd0, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::TerrainMaskBegun", 0x811860, first_0x811860, (&terrain_mask_begun), &g_repeats_zzzza);
static const uint8_t first_0x456aa0[] = {0x6a, 0xff, 0x68, 0xbb, 0xab, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::FriendsSaved", 0x456aa0, first_0x456aa0, (&friends_saved), &g_repeats_zzzza);
static const uint8_t first_0x59dc60[] = {0x6a, 0xff, 0x68, 0x5b, 0x25, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::PathPieceAdded", 0x59dc60, first_0x59dc60, (&path_piece_added), &g_repeats_zzzza);
static const uint8_t first_0x51e5d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xa1, 0x80, 0xa3, 0x33, 0x01};
REWRITE("RepeatsZZZZA::JetsBegun", 0x51e5d0, first_0x51e5d0, (&jets_begun), &g_repeats_zzzza);
static const uint8_t first_0x72ed10[] = {0x83, 0xec, 0x18, 0x53, 0x55, 0x56, 0x57, 0x8d, 0x44, 0x24, 0x14, 0x8b, 0xe9, 0x50};
REWRITE("RepeatsZZZZA::PathPieceShown", 0x72ed10, first_0x72ed10, (&path_piece_shown), &g_repeats_zzzza);
static const uint8_t first_0x870010[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x60, 0x27, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZA::SceneryItemSaid", 0x870010, first_0x870010, (&scenery_item_said), &g_repeats_zzzza);
static const uint8_t first_0x9ab8b0[] = {0x6a, 0xff, 0x68, 0x10, 0x17, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ShowButtonsColoured", 0x9ab8b0, first_0x9ab8b0, (&show_buttons_coloured), &g_repeats_zzzza);
static const uint8_t first_0xb32e20[] = {0x6a, 0xff, 0x68, 0xee, 0x2f, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::AnimalFileReadBegun", 0xb32e20, first_0xb32e20, (&animal_file_read_begun), &g_repeats_zzzza);
static const uint8_t first_0x87f7b0[] = {0x6a, 0xff, 0x68, 0xce, 0x39, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ShapeFileReadBegun", 0x87f7b0, first_0x87f7b0, (&shape_file_read_begun), &g_repeats_zzzza);
static const uint8_t first_0x774060[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xdb, 0x33, 0xed};
REWRITE("RepeatsZZZZA::AnyThatWait", 0x774060, first_0x774060, (&any_that_wait), &g_repeats_zzzza);
static const uint8_t first_0x736860[] = {0x6a, 0xff, 0x68, 0xdd, 0xd2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::PathEndEnded", 0x736860, first_0x736860, (&path_end_ended), &g_repeats_zzzza);
static const uint8_t first_0x98b850[] = {0x6a, 0xff, 0x68, 0x51, 0xde, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ShowEffectBegun", 0x98b850, first_0x98b850, (&show_effect_begun), &g_repeats_zzzza);
static const uint8_t first_0x4823c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x63, 0xe2, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZA::SolidDrawingSet", 0x4823c0, first_0x4823c0, (&solid_drawing_set), &g_repeats_zzzza);
static const uint8_t first_0x840900[] = {0x6a, 0xff, 0x68, 0xce, 0x08, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::SceneryBegun", 0x840900, first_0x840900, (&scenery_begun), &g_repeats_zzzza);
static const uint8_t first_0xa98c60[] = {0x6a, 0xff, 0x68, 0x73, 0x62, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::WayOverEdge", 0xa98c60, first_0xa98c60, (&way_over_edge), &g_repeats_zzzza);
static const uint8_t first_0x56a2e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x28, 0xf2, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZA::CarOffLift", 0x56a2e0, first_0x56a2e0, (&car_off_lift), &g_repeats_zzzza);
static const uint8_t first_0x56a1b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0xf2, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZA::CarOffBrakes", 0x56a1b0, first_0x56a1b0, (&car_off_brakes), &g_repeats_zzzza);
static const uint8_t first_0x8b5cc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZA::HeadTurned", 0x8b5cc0, first_0x8b5cc0, (&head_turned), &g_repeats_zzzza);
static const uint8_t first_0x9f6c90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0xa1, 0x6c, 0x3b, 0x10, 0x01};
REWRITE("RepeatsZZZZA::RideSeenFrom", 0x9f6c90, first_0x9f6c90, (&ride_seen_from), &g_repeats_zzzza);
static const uint8_t first_0x7cf350[] = {0x56, 0x8b, 0xf1, 0x83, 0xbe, 0x94, 0x01, 0x00, 0x00, 0xff, 0x0f, 0x84, 0x89, 0x02};
REWRITE("RepeatsZZZZA::SweeperGoesOn", 0x7cf350, first_0x7cf350, (&sweeper_goes_on), &g_repeats_zzzza);
static const uint8_t first_0x821020[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc0, 0xe5, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZA::TileBesideFound", 0x821020, first_0x821020, (&tile_beside_found), &g_repeats_zzzza);
static const uint8_t first_0xb8d9c0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x91, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZA::MateLookedFor", 0xb8d9c0, first_0xb8d9c0, (&mate_looked_for), &g_repeats_zzzza);
static const uint8_t first_0x778b00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x8b, 0xd9, 0x8b, 0x4b};
REWRITE("RepeatsZZZZA::GroupLooksForPool", 0x778b00, first_0x778b00, (&group_looks_for_pool), &g_repeats_zzzza);
static const uint8_t first_0xa29e80[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x4b, 0xc0, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ItemTakenFrom", 0xa29e80, first_0xa29e80, (&item_taken_from), &g_repeats_zzzza);
static const uint8_t first_0x7efce0[] = {0x6a, 0xff, 0x68, 0x69, 0xa2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::UniformsBegun", 0x7efce0, first_0x7efce0, (&uniforms_begun), &g_repeats_zzzza);
static const uint8_t first_0xb415f0[] = {0x6a, 0xff, 0x68, 0x7b, 0x44, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::AnimalMade", 0xb415f0, first_0xb415f0, (&animal_made), &g_repeats_zzzza);
static const uint8_t first_0xc9c210[] = {0x6a, 0xff, 0x68, 0x66, 0x45, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ShadowShadersFound", 0xc9c210, first_0xc9c210, (&shadow_shaders_found), &g_repeats_zzzza);
static const uint8_t first_0x9b37b0[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xd8, 0x00, 0x00};
REWRITE("RepeatsZZZZA::ShowValuesEdited", 0x9b37b0, first_0x9b37b0, (&show_values_edited), &g_repeats_zzzza);
static const uint8_t first_0x456200[] = {0x6a, 0xff, 0x68, 0x8e, 0xaa, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::FriendsRead", 0x456200, first_0x456200, (&friends_read), &g_repeats_zzzza);
static const uint8_t first_0x7897e0[] = {0x6a, 0xff, 0x68, 0x0b, 0x29, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::VisitorPageShown", 0x7897e0, first_0x7897e0, (&visitor_page_shown), &g_repeats_zzzza);
static const uint8_t first_0xa29b60[] = {0x6a, 0xff, 0x68, 0x01, 0xc0, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::ItemNamed", 0xa29b60, first_0xa29b60, (&item_named), &g_repeats_zzzza);
static const uint8_t first_0x989440[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x9c, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZA::EffectMoved", 0x989440, first_0x989440, (&effect_moved), &g_repeats_zzzza);
static const uint8_t first_0x4f0f30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZA::RideMarkerMoved", 0x4f0f30, first_0x4f0f30, (&ride_marker_moved), &g_repeats_zzzza);
static const uint8_t first_0xb47380[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x10, 0x4b, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZA::TaskGiven", 0xb47380, first_0xb47380, (&task_given), &g_repeats_zzzza);
static const uint8_t first_0x4f0c70[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x2b, 0x72, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZA::TrackButtonSet", 0x4f0c70, first_0x4f0c70, (&track_button_set), &g_repeats_zzzza);
static const uint8_t first_0x533ab0[] = {0x6a, 0xff, 0x68, 0xc1, 0xb1, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::QueueSignFound", 0x533ab0, first_0x533ab0, (&queue_sign_found), &g_repeats_zzzza);
static const uint8_t first_0x686550[] = {0x6a, 0xff, 0x68, 0xfb, 0xa3, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::DesignNameShown", 0x686550, first_0x686550, (&design_name_shown), &g_repeats_zzzza);
static const uint8_t first_0xc6af40[] = {0x6a, 0xff, 0x68, 0x10, 0x30, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::DebugWindowBegun", 0xc6af40, first_0xc6af40, (&debug_window_begun), &g_repeats_zzzza);
static const uint8_t first_0x86ebb0[] = {0x6a, 0xff, 0x68, 0x28, 0x25, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::AnyToBuy", 0x86ebb0, first_0x86ebb0, (&any_to_buy), &g_repeats_zzzza);
static const uint8_t first_0xbe5220[] = {0x6a, 0xff, 0x68, 0x1e, 0xe2, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZA::FileCopied", 0xbe5220, first_0xbe5220, (&file_copied), &g_repeats_zzzza);
static const uint8_t first_0x68c770[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0xb2, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZA::TrackFileOpened", 0x68c770, first_0x68c770, (&track_file_opened), &g_repeats_zzzza);
static const uint8_t first_0xb9c5f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x8b, 0x41, 0x64, 0x85, 0xc0};
REWRITE("RepeatsZZZZA::BrokenFencesFall", 0xb9c5f0, first_0xb9c5f0, (&broken_fences_fall), &g_repeats_zzzza);
